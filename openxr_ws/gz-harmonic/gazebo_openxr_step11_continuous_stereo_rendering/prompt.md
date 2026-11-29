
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
- ငါက Quest ကို တည့်တည့်ကြည့်ထားတဲ့ အချိန်ကို neutral pose အဖြစ် သက်မှတ်ပြီး 0.5 min (Roll=0,Pitch=0,Yaw=0) နေမယ်။
    - ပြီးရင် FLU အတိုင်း Yaw ညာ -90  degree လှည့်ပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း neutral pose လှည့်ပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း Yaw ဘယ် +90 degree ကို 0.5 min စောင့်မယ်။


- ပြီးရင် FLU အတိုင်း neutral pose လှည့်ပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU Pitch အတိုင်း အပေါ် ကို  -90  degree မော့်ကြည့်ပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း neutral pose လှည့်ပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU Pitch အတိုင်း အောက် ကို  +90  degree ငုံ့ကြည့်ပြီး 0.5 min စောင့်မယ်။

- ပြီးရင် FLU အတိုင်း neutral pose လှည့်ပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU Roll အတိုင်း ဘယ်ဘက် ကို  90  degree လှည့်ပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း neutral pose လှည့်ပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU Roll အတိုင်း ညာဘက် ကို  90  degree လှည့်ပြီး 0.5 min စောင့်မယ်။


Calibiration စလုပ်ရမယ့် အချိန် ကို 3 Rotational Dimensions နဲ့ State 12 ခု ရှိတယ်။ 

State တစ်ခု ချင်းစီကို မစခင် သင်က count up ရေးပြီး ငါ့ကို  instruction ပေးရမှာဖြစ်တယ်။ 
function က std::cout နဲ့ နောက် state တစ်ခု ကို ရွေ့ခိုင်းမှ ငါက ရွေ့ပေးမှာ ဖြစ်တယ်။


calibiratePosition() အတွက် ငါ့ရဲ့ algorithm  အကြမ်းဖျင်းမှာ အောက်ပါအတိုင်းဖြစ်သည်။
- ငါက Quest ကို တည့်တည့်ကြည့်ထားတဲ့ အချိန်ကို neutral pose အဖြစ် သက်မှတ်ပြီး 0.5 min (PoistionZ=0,PoistionY=0,PoistionX=0) နေမယ်။
    - ပြီးရင် FLU အတိုင်း PoistionX ရှေ့ 1 meter သွားပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း neutral pose ထားပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း PoistionX  အနောက် -1 meter သွားပြီး 0.5 min စောင့်မယ်။


- ပြီးရင် FLU အတိုင်း neutral pose လှည့်ပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း PoistionY  ဘယ်ဘက်ကို   +1 meter သွားပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း neutral pose ထားပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း PoistionY  ညာဘက်ကို   -1 meter သွားပြီး 0.5 min စောင့်မယ်။

- ပြီးရင် FLU အတိုင်း neutral pose လှည့်ပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း PoistionZ  အထက်ကို   +1 meter သွားပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း neutral pose ထားပြီး 0.5 min စောင့်မယ်။
    - ပြီးရင် FLU အတိုင်း PoistionZ  အောက်ကို   -1 meter သွားပြီး 0.5 min စောင့်မယ်။

Calibiration အောင်မြင်ရင် QML Gazebo plugin မှာ အစိမ်းနဲ့ပြပါ။ 
Calibiration အောင်မြင်ရင် QML Gazebo plugin မှာ အနီနဲ့ပြပါ။ 

အထူးသဖြင့် calibiration  ရပြီး data တွေကို မင်းဘယ်မှာ သိမ်းမလဲ။ ငါ့ကို အကြံပေးပါ။


