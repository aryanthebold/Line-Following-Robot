int ma1= 5;
int ma2= 6;
int mb1= 7;
int mb2= 8;
int s1= A0;
int s2= A1;
int s3= A2;
int sp1= 255;
int a,b,c;

void setup() {
  // put your setup code here, to run once:
pinMode(ma1, OUTPUT);
pinMode(ma2, OUTPUT);
pinMode(mb1, OUTPUT);
pinMode(mb2, OUTPUT);
pinMode(s1, INPUT);
pinMode(s2, INPUT);
pinMode(s3, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
a= analogRead(s1);
b= analogRead(s2);
c= analogRead(s3);

if (a==HIGH && b==LOW && c==HIGH){
  analogWrite(ma1, sp1);
  analogWrite(ma2,0);
  analogWrite(mb1, sp1);
  analogWrite(mb2,0);

}
else if (a==HIGH && b==HIGH && c==LOW){
  analogWrite(ma1, sp1);
  analogWrite(ma2,0);
  analogWrite(mb1,0);
  analogWrite(mb2, sp1);
}
else if (a==LOW && b==HIGH && c==HIGH){
  analogWrite(ma1, 0);
  analogWrite(ma2, sp1);
  analogWrite(mb1, sp1);
  analogWrite(mb2, 0);
}
else if (a==LOW && b==LOW && c==LOW){
  analogWrite(ma1, sp1);
  analogWrite(ma2,0);
  analogWrite(mb1, sp1);
  analogWrite(mb2,0);
}
else if (a==HIGH && b==HIGH && c==HIGH){
  analogWrite(ma1, sp1);
  analogWrite(ma2,0);
  analogWrite(mb1, sp1);
  analogWrite(mb2,0);
}
}








}
