//www.elegoo.com
//2016.12.9

#include <IRremote.hpp>

// IR Remote Button Definitions

#define POWER          0xBA45FF00
#define FUNC_STOP      0xB847FF00
#define VOL_PLUS       0xB946FF00
#define FAST_BACK      0xBB44FF00
#define PAUSE          0xBF40FF00
#define FAST_FORWARD   0xBC43FF00
#define DOWN           0xF807FF00
#define VOL_MINUS      0xEA15FF00
#define UP             0xF609FF00
#define EQ             0xE619FF00
#define ST_REPT        0xF20DFF00

#define BUTTON_0       0xE916FF00
#define BUTTON_1       0xF30CFF00
#define BUTTON_2       0xE718FF00
#define BUTTON_3       0xA15EFF00
#define BUTTON_4       0xF708FF00
#define BUTTON_5       0xE31CFF00
#define BUTTON_6       0xA55AFF00
#define BUTTON_7       0xBD42FF00
#define BUTTON_8       0xAD52FF00
#define BUTTON_9       0xB54AFF00

/*-----( Global Constants )-----*/
const int receiver = 11;      // Signal Pin of IR receiver to Arduino Digital Pin 11

int motor1pin1 = 8;
int motor1pin2 = 6;

int motor2pin3 = 4;
int motor2pin4 = 2;

/*-----( Function )-----*/
void translateIR(unsigned long value) {

  switch(value) {

    case POWER:        Serial.println("POWER"); break;
    case FUNC_STOP:    Serial.println("FUNC/STOP"); break;
    case VOL_PLUS:     Serial.println("VOL+"); break;
    case FAST_BACK:    Serial.println("FAST BACK"); break;
    case PAUSE:        Serial.println("PAUSE"); break;
    case FAST_FORWARD: Serial.println("FAST FORWARD"); break;
    case DOWN:         Serial.println("DOWN"); break;
    case VOL_MINUS:    Serial.println("VOL-"); break;
    case UP:           Serial.println("UP"); break;
    case EQ:           Serial.println("EQ"); break;
    case ST_REPT:      Serial.println("ST/REPT"); break;

    case BUTTON_0:     Serial.println("0"); break;
    case BUTTON_1:     Serial.println("1"); break;
    case BUTTON_2:     Serial.println("2"); break;
    case BUTTON_3:     Serial.println("3"); break;
    case BUTTON_4:     Serial.println("4"); break;
    case BUTTON_5:     Serial.println("5"); break;
    case BUTTON_6:     Serial.println("6"); break;
    case BUTTON_7:     Serial.println("7"); break;
    case BUTTON_8:     Serial.println("8"); break;
    case BUTTON_9:     Serial.println("9"); break;

    default:
      Serial.print("Other button: ");
      Serial.println(value, HEX);
      break;
  }
}


void setup() {
  // put your setup code here, to run once:

  Serial.begin(9600);
  Serial.println("IR Receiver Button Decode"); 
  IrReceiver.begin(receiver, ENABLE_LED_FEEDBACK);           // Start the receiver

  pinMode(motor1pin1,OUTPUT);
  pinMode(motor1pin2,OUTPUT);

  pinMode(motor2pin3,OUTPUT);
  pinMode(motor2pin4,OUTPUT);


}

// void loop() {
//   if (IrReceiver.decode()) {

//     Serial.print("Command: 0x");
//     Serial.println(IrReceiver.decodedIRData.command, HEX);

//     Serial.print("Raw data: 0x");
//     Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);

//     Serial.println("----------------");

//     IrReceiver.resume();
//   }
// }

void loop() {
  // put your main code here, to run repeatedly:
  // digitalWrite(motor1pin1, HIGH);
  // digitalWrite(motor1pin2, LOW);

  // digitalWrite(motor2pin3, HIGH);
  // digitalWrite(motor2pin4, LOW);
  //delay(1000);

  //digitalWrite(motor1pin1, LOW);
  //digitalWrite(motor1pin2, HIGH);
  //delay(1000);

  if (IrReceiver.decode()) {

    unsigned long value =
      IrReceiver.decodedIRData.decodedRawData;

    translateIR(value);

    if(value == POWER){
      digitalWrite(motor1pin1, HIGH);
      digitalWrite(motor1pin2, LOW);

      digitalWrite(motor2pin3, HIGH);
      digitalWrite(motor2pin4, LOW);
    }

    if(value == PAUSE){
      digitalWrite(motor1pin1, LOW);
      digitalWrite(motor1pin2, LOW);

      digitalWrite(motor2pin3, LOW);
      digitalWrite(motor2pin4, LOW);
    }

    IrReceiver.resume();
  }
}
