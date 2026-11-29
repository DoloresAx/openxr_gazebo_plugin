
ဒါဆိုရင် Auto Calibiration ရေးပေးမလား?
Gazebo မှာ START VR SESSION လို button ထုတ်ပါ။ AutoCalibiration Button ကို STOP CONTINUOUS TEST ရဲ့ အောက်မှာထားပါ။

AutoCalibiration Button ကိုနှိပ်တာနဲ့ 
calibirateQuest() ကို ခေါ်ရမှာဖြစ်ပြီး Function ကပို့တဲ့ instruction များကို AutoCalibiration Button အောက်မှာ Text အနေနဲ့ ဖော်ပြရမယ်။ CoutUp လည်းပါမယ်။

calibirateQuest() ရဲ့  algorithm  အကြမ်းဖျင်းမှာ အောက်ပါအတိုင်းဖြစ်သည်။
Reference Frame ကို FLU နဲ့ ပြောမယ်။ 
calibirateQuest() မှာ 
    - calibirateRollPitchYaw(),
    - calibiratePosition()

calibirateRollPitchYaw() အတွက် ငါ့ရဲ့ algorithm  အကြမ်းဖျင်းမှာ အောက်ပါအတိုင်းဖြစ်သည်။
- ငါက Quest ကို တည့်တည့်ကြည့်ထားတဲ့ အချိန်ကို neutral pose အဖြစ် သက်မှတ်ပြီး 10 second (Roll=0,Pitch=0,Yaw=0) နေမယ်။
    - ပြီးရင် FLU အတိုင်း Yaw ညာ -90  degree လှည့်ပြီး 10 second စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း neutral pose လှည့်ပြီး 10 second စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း Yaw ဘယ် +90 degree ကို 10 second စောင့်မယ်။


- ပြီးရင် FLU အတိုင်း neutral pose လှည့်ပြီး 10 second စောင့်မယ်။
    - ပြီးရင် FLU Pitch အတိုင်း အပေါ် ကို  -90  degree မော့်ကြည့်ပြီး 10 second စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း neutral pose လှည့်ပြီး 10 second စောင့်မယ်။
    - ပြီးရင် FLU Pitch အတိုင်း အောက် ကို  +90  degree ငုံ့ကြည့်ပြီး 10 second စောင့်မယ်။

- ပြီးရင် FLU အတိုင်း neutral pose လှည့်ပြီး 10 second စောင့်မယ်။
- ပြီးရင် FLU Roll အတိုင်း ဘယ်ဘက် ကို  90  degree လှည့်ပြီး 10 second စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း neutral pose လှည့်ပြီး 10 second စောင့်မယ်။
    - ပြီးရင် FLU Roll အတိုင်း ညာဘက် ကို  90  degree လှည့်ပြီး 10 second စောင့်မယ်။

FLU ကို right-handed axis အဖြစ်ယူပါ။ Roll ဘယ်ဘက်ကို `-90 degree`၊ ညာဘက်ကို `+90 degree` ဟု သတ်မှတ်ပါ။


Calibiration စလုပ်ရမယ့် အချိန် ကို 3 Rotational Dimensions နဲ့ State 12 ခု ရှိတယ်။ 

State တစ်ခု ချင်းစီကို မစခင် သင်က count up ရေးပြီး ငါ့ကို  instruction ပေးရမှာဖြစ်တယ်။ 
function က std::cout နဲ့ နောက် state တစ်ခု ကို ရွေ့ခိုင်းမှ ငါက ရွေ့ပေးမှာ ဖြစ်တယ်။


calibiratePosition() အတွက် ငါ့ရဲ့ algorithm  အကြမ်းဖျင်းမှာ အောက်ပါအတိုင်းဖြစ်သည်။
- ငါက Quest ကို တည့်တည့်ကြည့်ထားတဲ့ အချိန်ကို neutral pose အဖြစ် သက်မှတ်ပြီး 10 second (PoistionZ=0,PoistionY=0,PoistionX=0) နေမယ်။
    - ပြီးရင် FLU အတိုင်း PoistionX ရှေ့ 0.2 meter သွားပြီး 10 seconds စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း neutral pose ထားပြီး 5 seconds စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း PoistionX  အနောက် -0.2 meter သွားပြီး 10 seconds စောင့်မယ်။


- ပြီးရင် FLU အတိုင်း neutral pose လှည့်ပြီး 10 seconds စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း PoistionY  ဘယ်ဘက်ကို   +0.2 meter သွားပြီး 10 seconds စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း neutral pose ထားပြီး 5 seconds စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း PoistionY  ညာဘက်ကို   -0.2 meter သွားပြီး 10 seconds စောင့်မယ်။

- ပြီးရင် FLU အတိုင်း neutral pose လှည့်ပြီး 10 second စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း PoistionZ  အထက်ကို   +0.2 meter သွားပြီး 10 seconds စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း neutral pose ထားပြီး 5 second စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း PoistionZ  အောက်ကို   -0.2 meter သွားပြီး 10 seconds စောင့်မယ်။

Calibiration အောင်မြင်ရင် QML Gazebo plugin မှာ အစိမ်းနဲ့ပြပါ။ 
Calibiration အောင်မြင်ရင် QML Gazebo plugin မှာ အနီနဲ့ပြပါ။ 

အထူးသဖြင့် calibiration  ရပြီး data တွေကို မင်းဘယ်မှာ သိမ်းမလဲ။ ငါ့ကို အကြံပေးပါ။


INTEGRATION.md အတိုင်း Quest auto calibration ကို ချိတ်ဆက်ပြီးပါပြီ။
- `STOP CONTINUOUS TEST` အောက်ရှိ AutoCalibration panel တွင် instruction, READY/CANCEL, state အလိုက် count-up, success/fail status နှင့် report path ကိုပြသည်။ [GazeboOpenXR.qml](openxr_ws/gz-harmonic/gazebo_openxr_step11_continuous_stereo_rendering/qml/GazeboOpenXR.qml)
- Rotation hold များကို 10 sec၊ position move ကို 0.2 m ဖြင့်သတ်မှတ်ထားသည်။ Neutral return state သုံးခုကို 5 sec သတ်မှတ်ထားသည်။ State တစ်ခုပြီးတိုင်း partial report ကို `quest_calibration_last_attempt.json` တွင် သိမ်းသည်။ [QuestCalibration.cc](openxr_ws/gz-harmonic/gazebo_openxr_step11_continuous_stereo_rendering/src/QuestCalibration.cc)
- အောင်မြင်သော calibration ကို `$XDG_CONFIG_HOME/gazebo_openxr/quest_calibration.json`၊ သို့မဟုတ် `$XDG_CONFIG_HOME` မရှိလျှင် `~/.config/gazebo_openxr/quest_calibration.json` တွင် သိမ်းသည်။ Build အောင်မြင်ပြီး headset ပေါ် runtime calibration ကို ထပ်မံစမ်းသပ်ရန် လိုသေးသည်။ [INTEGRATION.md](openxr_ws/gz-harmonic/gazebo_openxr_step11_continuous_stereo_rendering/INTEGRATION.md)
