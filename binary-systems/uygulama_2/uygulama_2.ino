int ledpins[] = {7, 6, 5, 4, 3, 2, 1, 0};

byte arttir = 8;   // Başlat butonu
byte azalt = 9;    // Durdur butonu

int gecikme = 200;
byte sayac = 0;

bool calisiyor = false;

void setup() {
  for (int i = 0; i < 8; i++) {
    pinMode(ledpins[i], OUTPUT);
  }

  pinMode(arttir, INPUT);   // Harici pull-down var
  pinMode(azalt, INPUT);    // Harici pull-down var

}

void loop() {
  
  // IO8'e basınca sayaç 0'dan başlasın
  if (digitalRead(arttir) == HIGH) {
    calisiyor = true;
    ledGoster(sayac);
  }

  // IO9'a basınca dursun
  if (digitalRead(azalt) == HIGH) {
    calisiyor = false;
  }

  // Sayaç çalışıyorsa arttır
  if (calisiyor) {
    ledGoster(sayac);
    delay(gecikme);
    sayac++;
  }
}

void ledGoster(byte deger) {
  for (int j = 0; j < 8; j++) {
    if ((deger & (1 << j)) > 0) {
      digitalWrite(ledpins[j], HIGH);
    } else {
      digitalWrite(ledpins[j], LOW);
    }
  }
}