🚗 ESP32 Bluetooth RC Car with Motor Sound

This project turns an ESP32 into a Bluetooth-controlled RC car that not only drives but also plays startup and connection sounds using the DC motors themselves — just like a tiny speaker!

Instead of a buzzer, the L298N motor driver is used to vibrate the motors at specific frequencies to generate sound effects such as:

Startup tune (plays on power-up)

Connect/Disconnect tones when Bluetooth connects or disconnects

Fun sound on command

Error sound for invalid inputs

🧠 Features

Bluetooth remote control (use any serial Bluetooth controller app)

Smooth motor control with L298N driver

Sound effects generated directly through motor coils

Customizable tone frequencies and durations

🪛 Hardware Required
Component	Quantity	Notes
ESP32 Dev Board	1	Any model with Bluetooth
L298N Motor Driver	1	Dual-channel H-bridge
DC Motors	2	Used for both driving and sound
Battery	7.4V–12V	Li-ion or LiPo pack
Wires, chassis, wheels	As needed	Standard RC setup
⚡ Wiring
ESP32 Pin	L298N Pin	Description
26	IN1	Left Motor Forward
27	IN2	Left Motor Backward
14	IN3	Right Motor Forward
12	IN4	Right Motor Backward
5V	+5V	Power for logic
GND	GND	Common ground

Tip: Motors are powered through L298N’s 12V terminal. ESP32 can be powered separately via USB or 5V pin.

📱 Bluetooth Control

Pair your phone with ESP32_RC_CAR

Use a Bluetooth terminal or RC control app

Send the following commands:

Command	Action
F	Forward
B	Backward
L	Left
R	Right
G	Forward Left
I	Forward Right
H	Backward Left
J	Backward Right
S	Stop
X	Fun sound
🔊 Motor Sound Effects

Sound is generated using playMotorTone(freq, duration) which alternates motor directions at a given frequency to produce an audible tone.

Example startup tone:

void startupSound(){
  int notes[]={400,600,800,1000,1200};
  int dur[]={100,100,120,150,200};
  for(int i=0;i<5;i++){
    playMotorTone(notes[i], dur[i]);
    delay(30);
  }
}

🧩 Future Improvements

Add speed control using PWM

Use a dedicated buzzer instead of motors for cleaner tones

Add mobile app interface for control

📜 License

This project is licensed under the MIT License

Made with ❤️ by Aadil S P
