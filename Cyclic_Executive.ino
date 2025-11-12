int choiceLED = 0; //User LED Choice
int choiceInterval = 0; //User Interval Choice
int count = 0; //Keeps track on the inital question
int led1 = 2;
int led2 = 3;
int interval1 = 0; //Interval of the first led
int interval2 = 0; //Interval of the second led
bool blink1 = false;
bool blink2 = false;
unsigned long prevMillis1 = 0;
unsigned long prevMillis2 = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
}

typedef void (*taskFunction)();
taskFunction tasks[3] = {askUser, blinkFirst, blinkSecond};


void loop() {
  tasks[0]();
  tasks[1]();
  tasks[2]();
}

void askUser(){
   if(count == 0){
    Serial.print("What LED?(1 or 2) ");
    count++;
  }
}

void blinkFirst(){
  unsigned long currMillis = millis();
  if(blink1){
    if(interval1 == 0){
      digitalWrite(led1, LOW);
    }
    else if(currMillis - prevMillis1 >= interval1){
      prevMillis1 = currMillis;
      if(digitalRead(led1) == LOW){
        digitalWrite(led1, HIGH);
      }
      else{
        digitalWrite(led1, LOW);
      }
    }
  }
}

void blinkSecond(){
  unsigned long currMillis = millis();
  if(blink2){
    if(interval2 == 0){
      digitalWrite(led2, LOW);
    }
    else if(currMillis - prevMillis2 >= interval2){
      prevMillis2 = currMillis;
      if(digitalRead(led2) == LOW){
        digitalWrite(led2, HIGH);
      }
      else{
        digitalWrite(led2, LOW);
      }
    }
  }
}


void serialEvent(){
  while(Serial.available() == 0){}
  choiceLED = Serial.parseInt();
  Serial.println(choiceLED);

  Serial.print("What interval?(in msec) ");
  while(Serial.available() == 0){}
  choiceInterval = Serial.parseInt();
  Serial.println(choiceInterval);

  if(choiceLED == 1){
      blink1 = true;
      interval1 = choiceInterval;
    }
  else if(choiceLED == 2){
    blink2 = true;
    interval2 = choiceInterval;
  }
  count = 0;
}
