
int segmentPins[7] = {0, 1, 2, 3, 4, 5, 6};


int digit1 = 7;  
int digit2 = 8;   


int arttirButon = A4;
int azaltButon  = A5;

int sayi = 0;


// a, b, c, d, e, f, g
byte rakamlar[10][7] = {
  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}  // 9
};

bool oncekiArttir = LOW;
bool oncekiAzalt  = LOW;

void setup() {
  for (int i = 0; i < 7; i++) {
    pinMode(segmentPins[i], OUTPUT);
  }

  pinMode(digit1, OUTPUT);
  pinMode(digit2, OUTPUT);

  pinMode(arttirButon, INPUT);   
  pinMode(azaltButon, INPUT);    

  digitalWrite(digit1, HIGH); 
  digitalWrite(digit2, HIGH); 
}

void loop() {

  displayRefresh();

  bool simdikiArttir = digitalRead(arttirButon);
  bool simdikiAzalt  = digitalRead(azaltButon);

  if (simdikiArttir == HIGH && oncekiArttir == LOW) {
    sayi++;
    if (sayi > 99) {
      sayi = 0;
    }
  }

 
  if (simdikiAzalt == HIGH && oncekiAzalt == LOW) {
    sayi--;
    if (sayi < 0) {
      sayi = 99;
    }
  }

  oncekiArttir = simdikiArttir;
  oncekiAzalt  = simdikiAzalt;
}

void displayRefresh() {
  int onlar = sayi / 10;
  int birler = sayi % 10;


  digitalWrite(digit1, LOW); 
  digitalWrite(digit2, HIGH);  
  rakamGoster(onlar);
  delay(2);

  
  digitalWrite(digit1, HIGH);
  digitalWrite(digit2, LOW);  
  rakamGoster(birler);
  delay(2);
}

void rakamGoster(int rakam) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(segmentPins[i], rakamlar[rakam][i]);
  }
}