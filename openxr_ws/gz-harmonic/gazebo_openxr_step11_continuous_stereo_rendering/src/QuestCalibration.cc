#include "QuestCalibration.hh"
#include "XRPoseConverter.hh"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {
constexpr double PI = 3.14159265358979323846;
std::string JsonNumber(double d)
{
    if (!std::isfinite(d)) return "null";
    std::ostringstream s;
    s << std::setprecision(12) << d;
    return s.str();
}
std::string JsonString(const std::string &s)
{
    std::ostringstream o;
    o << '"';
    for (unsigned char c : s) {
        if (c == '"') o << "\\\"";
        else if (c == '\\') o << "\\\\";
        else if (c == '\n') o << "\\n";
        else if (c < 0x20) { o << "\\u" << std::hex << std::setfill('0') << std::setw(4) << int(c) << std::dec; }
        else o << char(c);
    }
    o << '"';
    return o.str();
}
} // namespace

// AKM ADD
void QuestCalibration::Accumulator::Add(const gz::math::Pose3d &pose)
{
    const auto &p=pose.Pos();
    sum += p;
    sumSquares += gz::math::Vector3d(p.X()*p.X(), p.Y()*p.Y(), p.Z()*p.Z());
    const auto &q=pose.Rot();
    if (count==0) reference=q;
    double w=q.W(),x=q.X(),y=q.Y(),z=q.Z();
    if (reference.W()*w+reference.X()*x+reference.Y()*y+reference.Z()*z<0) {
        w=-w;x=-x;y=-y;z=-z;
    }
    qw+=w;qx+=x;qy+=y;qz+=z;
    ++count;
}

gz::math::Pose3d QuestCalibration::Accumulator::Mean() const
{
    if (count == 0) return {};
    const auto pos=sum/double(count);
    gz::math::Quaterniond q(qw,qx,qy,qz);
    q.Normalize();
    return {pos,q};
}

double QuestCalibration::Accumulator::PosStdDev() const
{
    if (count==0) return 0;
    const auto avg=sum/double(count);
    const auto sq=sumSquares/double(count);
    const double variance=std::max(0.0,sq.X()-avg.X()*avg.X())+
        std::max(0.0,sq.Y()-avg.Y()*avg.Y())+
        std::max(0.0,sq.Z()-avg.Z()*avg.Z());
    return std::sqrt(variance);
}

double QuestCalibration::Accumulator::OrientationDispersion() const
{
    if (count==0) return 0;
    const double length=std::sqrt(qw*qw+qx*qx+qy*qy+qz*qz)/double(count);
    return 2.0*std::acos(std::clamp(length,0.0,1.0));
}

std::vector<QuestCalibration::Step> QuestCalibration::MakeSteps(Mode mode)
{
    std::vector<Step> out;
    auto put=[&](bool rot,int axis,double value,const std::string &label) {
        out.push_back({rot,axis,value,label});
    };
    if (mode!=Mode::Position) {
        put(true,2,0,"Neutral pose: look straight ahead and remain still");
        put(true,2,-PI/2,"Yaw RIGHT -90 degrees; then hold still");
        put(true,2,0,"Return to neutral orientation; hold still");
        put(true,2, PI/2,"Yaw LEFT +90 degrees; then hold still");
        put(true,1,0,"Return to neutral orientation; hold still");
        put(true,1,-PI/2,"Pitch UP -90 degrees; then hold still");
        put(true,1,0,"Return to neutral orientation; hold still");
        put(true,1, PI/2,"Pitch DOWN +90 degrees; then hold still");
        put(true,0,0,"Return to neutral orientation; hold still");
        put(true,0, PI/2,"Roll LEFT +90 degrees (requested convention); hold still");
        put(true,0,0,"Return to neutral orientation; hold still");
        put(true,0,-PI/2,"Roll RIGHT -90 degrees; hold still");
    }
    if (mode!=Mode::Rotation) {
        put(false,0,0,"Position neutral: stand safely, look straight; hold still");
        put(false,0,1,"Move FORWARD +X 1 metre, if safe; hold still");
        put(false,0,0,"Return to starting position; hold still");
        put(false,0,-1,"Move BACKWARD -X 1 metre, if safe; hold still");
        put(false,1,0,"Return to starting position; hold still");
        put(false,1,1,"Move LEFT +Y 1 metre, if safe; hold still");
        put(false,1,0,"Return to starting position; hold still");
        put(false,1,-1,"Move RIGHT -Y 1 metre, if safe; hold still");
        put(false,2,0,"Return to starting position; hold still");
        put(false,2,1,"Move UP +Z 1 metre ONLY if safely possible; hold still");
        put(false,2,0,"Return to starting position; hold still");
        put(false,2,-1,"Move DOWN -Z 1 metre ONLY if safely possible; hold still");
    }
    return out;
}

void QuestCalibration::StartLocked(Mode mode)
{
    mode_=mode; steps_=MakeSteps(mode);results_.clear();results_.reserve(steps_.size());
    index_=0;seconds_=0;accumulator_={};resultPath_.clear();stage_=Stage::Instruction;
    std::cout << "[AKM Calibration] START: " << steps_.size()
              << " states; each hold 30 seconds. Move BEFORE pressing Ready.\n";
    AnnounceLocked();
}
void QuestCalibration::calibirateQuest(){std::lock_guard<std::mutex> l(mutex_);StartLocked(Mode::All);}
void QuestCalibration::calibirateRollPitchYaw(){std::lock_guard<std::mutex> l(mutex_);StartLocked(Mode::Rotation);}
void QuestCalibration::calibiratePosition(){std::lock_guard<std::mutex> l(mutex_);StartLocked(Mode::Position);}

void QuestCalibration::AnnounceLocked()
{
    if (index_>=steps_.size()) return;
    const auto &s=steps_[index_];
    instruction_="State "+std::to_string(index_+1)+"/"+std::to_string(steps_.size())+
        " | "+(s.rotation?"Rotation":"Position")+": "+s.label+
        ". Press READY only after reaching the pose. Hold for 30 seconds.";
    std::cout<<"[AKM Calibration] NEXT: "<<instruction_<<std::endl;
}
void QuestCalibration::ReadyForState()
{
    std::lock_guard<std::mutex> l(mutex_);
    if (stage_!=Stage::Instruction) return;
    accumulator_={};seconds_=0;began_=Clock::now();stage_=Stage::Recording;
    std::cout<<"[AKM Calibration] COUNT UP state "<<index_+1<<": 0/30 seconds\n";
}
void QuestCalibration::Cancel()
{
    std::lock_guard<std::mutex> l(mutex_);
    stage_=Stage::Cancelled;instruction_="Calibration cancelled; no data applied";
    std::cout<<"[AKM Calibration] Cancelled\n";
}
void QuestCalibration::AddOpenXRPose(const XrPosef &pose)
{
    // Caller supplies a pose only when xrLocateViews viewState validity bits pass.
    const auto converted=XRPoseConverter::Convert(pose);
    std::lock_guard<std::mutex> l(mutex_);
    if (stage_==Stage::Recording) accumulator_.Add(converted);
}
void QuestCalibration::Tick()
{
    std::lock_guard<std::mutex> l(mutex_);
    if (stage_!=Stage::Recording) return;
    const int elapsed=int(std::chrono::duration_cast<std::chrono::seconds>(Clock::now()-began_).count());
    const int count=std::clamp(elapsed,0,kSeconds);
    if (count!=seconds_) {
        seconds_=count;
        std::cout<<"[AKM Calibration] COUNT UP state "<<index_+1<<": "<<seconds_<<"/30 seconds"
                 <<" | samples="<<accumulator_.count<<std::endl;
    }
    if (seconds_>=kSeconds) CompleteHoldLocked();
}
void QuestCalibration::CompleteHoldLocked()
{
    Result r; r.step=steps_[index_];r.samples=accumulator_.count;
    r.captured=r.samples>=kMinSamples;
    r.stabilityMeters=accumulator_.PosStdDev();
    r.orientationSpreadRadians=accumulator_.OrientationDispersion();
    if (r.captured) r.pose=accumulator_.Mean();
    if (!r.captured || r.stabilityMeters>0.15 || r.orientationSpreadRadians>0.20) {
        std::cout<<"[AKM Calibration] HOLD REJECTED: insufficient tracking or movement ("
                 <<r.samples<<" samples, deviation="<<r.stabilityMeters
                 <<" m, angular spread="<<r.orientationSpreadRadians<<" rad). Retry.\n";
        instruction_="Hold rejected: move less and ensure tracking is valid. Press READY to retry this state.";
        stage_=Stage::Instruction;accumulator_={};seconds_=0;return;
    }
    results_.push_back(r);
    std::cout<<"[AKM Calibration] COMPLETE state "<<index_+1
             <<"/"<<steps_.size()<<" ("<<r.samples<<" samples)\n";
    ++index_;seconds_=0;accumulator_={};
    if (index_<steps_.size()) {stage_=Stage::Instruction;AnnounceLocked();}
    else FinishLocked();
}
bool QuestCalibration::ValidateLocked()
{
    if (results_.size()!=steps_.size()) return false;
    bool pass=true;
    for (std::size_t i=0;i<results_.size();++i) {
        auto &r=results_[i];
        if (r.step.target==0) {
            r.valid=r.captured;
            // The 2nd and subsequent neutral holds must return near the first
            // neutral pose of the current phase, rather than simply be stable.
            const std::size_t phaseStart=(mode_==Mode::All && !r.step.rotation)?12:0;
            if (i>phaseStart) {
                const auto &baseline=results_[phaseStart].pose;
                const auto distance=(r.pose.Pos()-baseline.Pos()).Length();
                const auto rel=baseline.Rot().Inverse()*r.pose.Rot();
                const double angle=2.0*std::acos(std::clamp(std::abs(rel.W()),0.0,1.0));
                // Rotation section: yaw movement can shift position slightly.
                r.valid=distance<0.30 && angle<25.0*PI/180.0;
            }
            if (!r.valid) pass=false;
            continue;
        }
        if (i==0 || !results_[i-1].captured) {r.valid=false;pass=false;continue;}
        const auto &neutral=results_[i-1].pose;
        const auto &motion=r.pose;
        gz::math::Vector3d delta;
        if (r.step.rotation) {
            auto relative=neutral.Rot().Inverse()*motion.Rot();
            delta=relative.Euler();
        } else {
            delta=neutral.Rot().Inverse().RotateVector(motion.Pos()-neutral.Pos());
        }
        r.observed=delta;
        const double axis=(r.step.axis==0?delta.X():r.step.axis==1?delta.Y():delta.Z());
        const double side=(r.step.axis==0?std::max(std::abs(delta.Y()),std::abs(delta.Z())):
           r.step.axis==1?std::max(std::abs(delta.X()),std::abs(delta.Z())):
           std::max(std::abs(delta.X()),std::abs(delta.Y())));
        // Thresholds validate dominant axis and sign. They DO NOT guarantee exact
        // 90 degrees or 1 metre; observed magnitude is saved for inspection.
        const double minimum=std::abs(r.step.target)*0.65;
        r.valid=(axis*r.step.target>0 && std::abs(axis)>minimum && std::abs(axis)>side*1.2);
        if (!r.valid) pass=false;
        std::cout<<"[AKM Calibration] State "<<i+1<<" observed axis="<<axis
                 <<(r.step.rotation?" rad":" m")<<" expected sign="
                 <<(r.step.target>0?"+":"-")<<" => "<<(r.valid?"OK":"FAILED")<<std::endl;
    }
    return pass;
}
void QuestCalibration::FinishLocked()
{
    const bool success=ValidateLocked();
    stage_=success?Stage::Success:Stage::Failed;
    instruction_=success?"Calibration PASSED. Verify saved report before applying camera pose."
                        :"Calibration FAILED. Check sign conventions and motion directions; do not apply to camera.";
    resultPath_=SaveLocked(success);
    if (resultPath_.empty()) {
        stage_=Stage::Failed;instruction_="Calibration completed but saving failed. No data applied.";
    }
    std::cout<<"[AKM Calibration] "<<(stage_==Stage::Success?"SUCCESS":"FAILED")
             <<" | file="<<resultPath_<<std::endl;
}
std::string QuestCalibration::SaveLocked(bool success) const
{
    namespace fs=std::filesystem;
    try {
        const char *xdg=std::getenv("XDG_CONFIG_HOME");
        const char *home=std::getenv("HOME");
        if ((!xdg||!*xdg)&&(!home||!*home)) return {};
        const fs::path config=(xdg&&*xdg)?fs::path(xdg):fs::path(home)/".config";
        const fs::path dir=config/"gazebo_openxr";
        fs::create_directories(dir);
        // Never overwrite the last PASSED calibration with a failed attempt.
        const fs::path destination=dir/(success?"quest_calibration.json":"quest_calibration_last_attempt.json");
        const fs::path temp=dir/(success?"quest_calibration.json.tmp":"quest_calibration_last_attempt.json.tmp");
        std::ofstream out(temp,std::ios::trunc);
        if (!out) return {};
        std::time_t now=std::time(nullptr);
        out<<"{\n  \"schema_version\": 1,\n  \"reference_space\": \"LOCAL\",\n"
           <<"  \"coordinate_system\": \"FLU\",\n  \"session_time_unix\": "<<now<<",\n"
           <<"  \"hold_seconds\": 30,\n  \"passed\": "<<(success?"true":"false")<<",\n"
           <<"  \"auto_apply\": false,\n  \"states\": [\n";
        for (std::size_t i=0;i<results_.size();++i) {
            const auto &r=results_[i];
            const auto &p=r.pose.Pos();const auto &q=r.pose.Rot();
            out<<"    {\"index\": "<<i+1<<", \"phase\": "<<JsonString(r.step.rotation?"rotation":"position")
               <<", \"instruction\": "<<JsonString(r.step.label)
               <<", \"axis\": "<<r.step.axis<<", \"target\": "<<JsonNumber(r.step.target)
               <<", \"samples\": "<<r.samples<<", \"stability_m\": "<<JsonNumber(r.stabilityMeters)
               <<", \"orientation_spread_rad\": "<<JsonNumber(r.orientationSpreadRadians)
               <<", \"passed\": "<<(r.valid?"true":"false")
               <<", \"position_flu\": ["<<JsonNumber(p.X())<<","<<JsonNumber(p.Y())<<","<<JsonNumber(p.Z())<<"]"
               <<", \"quaternion_wxyz\": ["<<JsonNumber(q.W())<<","<<JsonNumber(q.X())<<","<<JsonNumber(q.Y())<<","<<JsonNumber(q.Z())<<"]"
               <<", \"observed_rpy_or_xyz\": ["<<JsonNumber(r.observed.X())<<","<<JsonNumber(r.observed.Y())<<","<<JsonNumber(r.observed.Z())<<"]}"
               <<(i+1==results_.size()?"\n":",\n");
        }
        out<<"  ]\n}\n";out.flush();if (!out) return {};out.close();
        if (success && fs::exists(destination))
            fs::copy_file(destination,dir/"quest_calibration.json.bak",fs::copy_options::overwrite_existing);
        fs::rename(temp,destination);
        return destination.string();
    } catch (const std::exception &ex) {
        std::cerr<<"[AKM Calibration] Save failed: "<<ex.what()<<std::endl;
        return {};
    }
}
QuestCalibration::Snapshot QuestCalibration::GetSnapshot() const
{
    std::lock_guard<std::mutex> l(mutex_);
    Snapshot s; s.instruction=instruction_;s.seconds=seconds_;s.samples=accumulator_.count;
    s.state=steps_.empty()?0:int(std::min(index_+1,steps_.size()));s.total=int(steps_.size());
    s.phase=(index_<steps_.size()?(steps_[index_].rotation?"Rotation":"Position"):"Completed");
    s.phaseState=(index_<steps_.size()?int(index_ % 12)+1:12);
    s.resultPath=resultPath_;
    switch(stage_) {
        case Stage::Idle:s.status="idle";break;
        case Stage::Instruction:s.status="instruction";break;
        case Stage::Recording:s.status="recording";break;
        case Stage::Success:s.status="success";break;
        case Stage::Failed:s.status="failed";break;
        case Stage::Cancelled:s.status="cancelled";break;
    }
    return s;
}
// AKM END
