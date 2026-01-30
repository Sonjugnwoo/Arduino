// -----------------------------
// 핀 설정
// -----------------------------
int IR1 = A1;   // 적외선(IR) 센서 1
int IR2 = A0;   // 적외선(IR) 센서 2

int trigPin = 5;   // 초음파 센서 트리거 핀
int echoPin = 3;   // 초음파 센서 에코 핀

int pinDIR1 = 8;   // 모터1 방향 제어 핀
int pinPWM1 = 9;   // 모터1 속도(PWM) 제어 핀
int pinDIR2 = 7;   // 모터2 방향 제어 핀
int pinPWM2 = 6;   // 모터2 속도(PWM) 제어 핀

// 모터 및 회전 방향 정의
int motor1 = 1;
int motor2 = 2;
int turnCW = 1;    // 시계 방향
int turnCWW = 2;   // 반시계 방향

// 기본 속도 정의
int Speed = 70;
int POW = 65;

// -----------------------------
// 초기 설정
// -----------------------------
void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(pinDIR1, OUTPUT);
  pinMode(pinPWM1, OUTPUT);
  pinMode(pinDIR2, OUTPUT);
  pinMode(pinPWM2, OUTPUT);

  // 시작시 전진 
  Forward(POW);
}

void loop() {
  int IRdata1 = digitalRead(IR1); // IR 센서1 값 읽기
  int IRdata2 = digitalRead(IR2); // IR 센서2 값 읽기

  long distance = GetDistance();  // 초음파 거리 측정

  // 매우 가까운 경우 (장애물 거리 5cm 미만)
  if(distance < 5)
    motorvoid(Speed);    // 장애물 회피 경로 수행
  else  {
  // 양쪽 IR센서 모두 장애물 감지 → 후진 후 우회전 및 경로 탐색
    if(IRdata1 == 0 && IRdata2 == 0){
      Backward(Speed);
      delay(650);
      Right(Speed);
      delay(700);
      Forward(POW); 
      delay(1400);     
      Left(Speed);
      delay(350);
      Forward(POW);
      delay(600);
      Right(Speed);
      delay(200);
      Left(Speed);
      delay(150);
    }
    // 왼쪽 IR센서만 장애물 감지
    else if(IRdata1 == 0 && IRdata2 != 0){    
      Left(Speed);
      delay(200);
      Forward(POW);   
    }
    // 기본 전진
    else  
      Forward(POW);
  }
}

// -----------------------------
// 모터 제어 함수
// -----------------------------
void motorDrive(int motorNumber, int motorDirection, int motorSpeed)
{
  if(motorNumber == motor1)
  {
    digitalWrite(pinDIR1, motorDirection);
    analogWrite(pinPWM1, motorSpeed);
  }
  else
  {
    digitalWrite(pinDIR2, motorDirection);
    analogWrite(pinPWM2, motorSpeed);
  }
}

// -----------------------------
// 초음파 거리 측정 함수
// -----------------------------
int GetDistance()
{
  long duration;
  long distance;

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);            // 안정화 대기
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);           // 초음파 신호 송신
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);   // 초음파 반사 시간 읽기
  distance = (duration / 2) / 29.1;    // 시간 → 거리(cm) 변환

  return distance;  // 거리 반환
}
// -----------------------------
// 장애물 회피용 동작 시퀀스
// -----------------------------
void motorvoid(int motorSpeed)
{
  Backward(motorSpeed);
  delay(600);
  Right(motorSpeed);
  delay(900);
  Forward(motorSpeed);
  delay(2700);
  Left(motorSpeed);
  delay(1600);
  Forward(motorSpeed);
  delay(1000);
  Left(motorSpeed);
  delay(150);
  Forward(motorSpeed);
  delay(300);
  Left(motorSpeed);
  delay(100);
  Forward(motorSpeed);
  delay(550);
  Left(motorSpeed);
  delay(100);
  Forward(motorSpeed);
  delay(400);
  Right(motorSpeed);
  delay(300);
  Forward(motorSpeed);
  delay(100);
  Left(motorSpeed);
  delay(200);
  
  
}
// -----------------------------
// 기본 이동 함수들
// -----------------------------
 void Stop(){
  analogWrite(pinPWM1, 0);
  analogWrite(pinPWM2, 0);
}
// 우회전
 void Right(int motorSpeed){
  motorDrive(motor1, LOW, motorSpeed);
  motorDrive(motor2, LOW, motorSpeed);
}
// 전진
void Forward(int motorSpeed){
  motorDrive(motor1, HIGH, motorSpeed);
  motorDrive(motor2, LOW, motorSpeed);
}
// 좌회전
void Left(int motorSpeed){
  motorDrive(motor1, HIGH, motorSpeed);
  motorDrive(motor2, HIGH, motorSpeed);
}
// 후진 
void Backward(int motorSpeed){
  motorDrive(motor1, LOW, motorSpeed);
  motorDrive(motor2, HIGH, motorSpeed);
}



