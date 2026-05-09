byte smiley[8] = {
  B00000000,
  B00000000,
  B01100110,
  B01100110,
  B00000000,
  B00111100,
  B00111100,
  B00000000
};
void clearRows() {
  PORTD = 0x00;
}

void clearCols() {
  PORTB = 0x00;
  PORTC = 0x00;
}

void setCols(byte data) {
  PORTB = data & 0b00111111;

  PORTC = 0x00;
  if (data & (1 << 6)) PORTC |= (1 << PC0);
  if (data & (1 << 7)) PORTC |= (1 << PC1);
}

void setup() {
  DDRD = 0xFF;          // IO0-IO7 = PD0-PD7
  DDRB = 0b00111111;    // IO8-IO13 = PB0-PB5
  DDRC = 0b00000011;    // AD0-AD1 = PC0-PC1

  clearRows();
  clearCols();
}

void loop() {
  for (byte row = 0; row < 8; row++) {
    clearRows();
    clearCols();

    // Veriyi tersleyerek gönderiyoruz: 1'ler LOW, 0'lar HIGH olacak
    setCols(~smiley[row]); 
    
    PORTD = (1 << row);

    delay(2);
  }
}