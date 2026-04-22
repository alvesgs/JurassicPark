#include <LiquidCrystal_I2C.h>
#include <IRremote.h>
 
LiquidCrystal_I2C lcd(39, 16, 2);
const int RECV_PIN = 11;
 
// Personagens em Pixels
byte dinoCorpo[8] = { B00111, B00101, B00111, B00100, B01110, B01010, B01010, B00000 };
byte dinoAbaixado[8] = { B00000, B00000, B00000, B00000, B00111, B01111, B01010, B00000 };
byte cacto[8] = { B00100, B00101, B10101, B10111, B11100, B00100, B00100, B00100 };
byte ptero[8] = { B00100, B10101, B01110, B11111, B01110, B10101, B00100, B00000 };
 
// Variáveis de Controle
int posDinoY = 1;      
bool abaixado = false;
int colObstaculo = 15;
int tipoObstaculo = 0;
int pontuacao = 0;
int velocidade = 250; // Velocidade inicial (mais lento = mais fácil no início)
bool jogoAtivo = true;
unsigned long tempoPulo = 0;
 
void setup() {
  lcd.init();
  lcd.backlight();
  IrReceiver.begin(RECV_PIN, ENABLE_LED_FEEDBACK);
 
  lcd.createChar(0, dinoCorpo);
  lcd.createChar(1, cacto);
  lcd.createChar(2, ptero);
  lcd.createChar(3, dinoAbaixado);
 
  lcd.setCursor(0,0);
  lcd.print("Corra,.,Dino!Corra!");
  delay(2000);
}
 
void loop() {
  if (jogoAtivo) {
    checkInput();
 
    // Lógica do Pulo: volta ao chão após 600ms
    if (posDinoY == 0 && millis() - tempoPulo > 600) {
      posDinoY = 1;
    }
 
    lcd.clear();
   
    // Desenha Dino
    lcd.setCursor(2, posDinoY);
    if (abaixado && posDinoY == 1) {
      lcd.write(byte(3)); // Abaixado
    } else {
      lcd.write(byte(0)); // Normal
    }
   
    // Desenha Obstáculo
    lcd.setCursor(colObstaculo, (tipoObstaculo == 0) ? 1 : 0);
    lcd.write(byte(tipoObstaculo + 1));
   
    colObstaculo--;
 
    // Quando o obstáculo sai da tela
    if (colObstaculo < 0) {
      colObstaculo = 15;
      tipoObstaculo = random(0, 2);
      pontuacao++;
 
      // Aumenta velocidade a cada 5 obstáculos
      if (pontuacao > 0 && pontuacao % 5 == 0) {
        if (velocidade > 60) { // Limite para não ficar impossível
          velocidade -= 40;
        }
      }
    }
 
    // Lógica de Colisão
    if (colObstaculo == 2) {
      if (tipoObstaculo == 0 && posDinoY == 1) gameOver();
      if (tipoObstaculo == 1 && !abaixado && posDinoY == 1) gameOver();
      if (tipoObstaculo == 1 && posDinoY == 0) gameOver(); // Ptero no alto pega o dino pulando
    }
 
    delay(velocidade);
    abaixado = false;
  }
}
 
void checkInput() {
  if (IrReceiver.decode()) {
    uint16_t comando = IrReceiver.decodedIRData.command;
 
    if (comando == 0x0C) { // Botão 1 - PULAR
      if (posDinoY == 1) {
          posDinoY = 0;
          tempoPulo = millis();
          abaixado = false;
      }
    }
    else if (comando == 0x16) { // Botão 0 - ABAIXAR
      if (posDinoY == 1) {
          abaixado = true;
      }
    }
    IrReceiver.resume();
  }
}
 
void gameOver() {
  jogoAtivo = false;
  lcd.clear();
  lcd.setCursor(3, 0);
  lcd.print("GAME OVER!");
  lcd.setCursor(3, 1);
  lcd.print("Score: ");
  lcd.print(pontuacao);
  delay(3000);
   
  // Reseta o jogo para os valores iniciais
  pontuacao = 0;
  velocidade = 250;
  colObstaculo = 15;
  posDinoY = 1;
  abaixado = false;
  jogoAtivo = true;
}
 