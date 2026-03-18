#define ledR 8;
#define ledG 7;
#define buzzer 2;
void setup(){
    Serial.begin(9600);
    pinMode(ledR, OUTPUT);
    pinMode(ledG, OUTPUT);
    pinMode(buzzer, OUTPUT);
}

void loop(){
    if(Serial.available()>0){
        char comando = serial.read();
        if(comando == 'R'){
            digitalWrite(ledR,HIGH);
            tone(8, 4000);
            digitalWrite(ledG, LOW);
        }
        else if(comando == 'G'){
            digitalWrite(ledR,LOW);
            digitalWrite(ledG,HIGH);
            tone(0, 0);
        }
    }
}