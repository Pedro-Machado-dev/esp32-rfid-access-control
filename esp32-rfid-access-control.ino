#include <EEPROM.h>
#include <SPI.h>
#include <Wire.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>
#include "RTClib.h"

// LCD I2C 20x4
LiquidCrystal_I2C lcd(0x27, 20, 4);

// RTC DS3231
RTC_DS3231 rtc;
bool rtcOk = false;

// Variáveis de data e hora
int h, m, s, dd, mm;

// Variável usada para alternar bloqueio/desbloqueio
int aux = 0;

// Pinos
constexpr uint8_t rele = 33;
constexpr uint8_t botaoLimpa = 14;
constexpr uint8_t botaoSelecao = 12; // Reservado, não usado na lógica atual
constexpr uint8_t funcionamento = 27; // Reservado, não usado na lógica atual
constexpr uint8_t falha = 26;         // Reservado, não usado na lógica atual

// RFID
constexpr uint8_t RST_PIN = 2;
constexpr uint8_t SS_PIN = 5;

MFRC522 mfrc522(SS_PIN, RST_PIN);

// Controle do sistema
boolean programMode = false;

uint8_t successRead;

byte storedCard[4];
byte readCard[4];
byte cartaoMestre[4];

// Protótipos das funções
void desbloqueio();
void bloqueio();
void relogio();
void printTwoDigits(uint8_t value);

uint8_t getID();

void readID(uint8_t number);
void writeID(byte a[]);
void deleteID(byte a[]);

boolean checkTwo(byte a[], byte b[]);
uint8_t findIDSLOT(byte find[]);
boolean findID(byte find[]);
boolean verificaMestre(byte test[]);

bool monitorBotaoLimpa(uint32_t interval);

void setup()
{
  Serial.begin(9600);

  SPI.begin();
  mfrc522.PCD_Init();

  EEPROM.begin(1024);

  lcd.init();
  lcd.backlight();

  rtcOk = rtc.begin();

  pinMode(botaoLimpa, INPUT_PULLUP);
  pinMode(botaoSelecao, INPUT_PULLUP);
  pinMode(funcionamento, INPUT);
  pinMode(falha, INPUT);
  pinMode(rele, OUTPUT);

  digitalWrite(rele, LOW);

  lcd.setCursor(0, 0);
  lcd.print("SafeGuard Technology");
  lcd.setCursor(0, 2);
  lcd.print("Maquina 001");

  Serial.println(F("Controle de Acesso v0.1"));

  if (!rtcOk) {
    Serial.println(F("Erro: RTC nao encontrado"));
    lcd.setCursor(0, 3);
    lcd.print(" RTC nao encontrado ");
    delay(2000);
  }

  // Para ajustar o RTC uma vez, descomente uma das linhas abaixo:
  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  // rtc.adjust(DateTime(2026, 6, 23, 10, 30, 0));

  // Limpa a EEPROM quando o botão limpa é pressionado
  if (digitalRead(botaoLimpa) == LOW) {
    Serial.println(F("Botao de formatacao apertado"));
    Serial.println(F("Voce tem 10 segundos para cancelar"));
    Serial.println(F("Isso vai apagar todos os registros e nao tem como desfazer"));

    bool buttonState = monitorBotaoLimpa(10000);

    if (buttonState == true && digitalRead(botaoLimpa) == LOW) {
      Serial.println(F("Inicio da formatacao da EEPROM"));

      for (uint16_t x = 0; x < EEPROM.length(); x++) {
        if (EEPROM.read(x) != 0) {
          EEPROM.write(x, 0);
        }
      }

      EEPROM.commit();
      Serial.println(F("EEPROM formatada com sucesso"));
    }
    else {
      Serial.println(F("Formatacao cancelada"));
    }
  }

  // Verifica se o cartão mestre já foi definido
  if (EEPROM.read(1) != 143) {
    Serial.println(F("Cartao Mestre nao definido"));
    Serial.println(F("Leia um chip para definir o Cartao Mestre"));

    lcd.setCursor(0, 3);
    lcd.print(" Sem Cartao Mestre  ");

    do {
      successRead = getID();
    }
    while (!successRead);

    for (uint8_t j = 0; j < 4; j++) {
      EEPROM.write(2 + j, readCard[j]);
    }

    EEPROM.write(1, 143);
    EEPROM.commit();

    Serial.println(F("Cartao Mestre definido"));

    lcd.setCursor(0, 3);
    lcd.print("Cartao Mestre salvo ");
    delay(1000);
  }

  Serial.println(F("-------------------"));
  Serial.println(F("UID do Cartao Mestre"));

  for (uint8_t i = 0; i < 4; i++) {
    cartaoMestre[i] = EEPROM.read(2 + i);
    Serial.print(cartaoMestre[i], HEX);
  }

  Serial.println();
  Serial.println(F("-------------------"));
  Serial.println(F("Tudo esta pronto"));
  Serial.println(F("Aguardando chips para leitura"));

  lcd.setCursor(0, 3);
  lcd.print("Status: BLOQUEADA   ");

  relogio();
  delay(1000);
}

void loop()
{
  do {
    successRead = getID();

    // Botão de limpeza pressionado durante o funcionamento
    if (digitalRead(botaoLimpa) == LOW) {
      Serial.println(F("Botao de formatacao apertado"));
      Serial.println(F("O Cartao Mestre sera apagado em 10 segundos"));

      bool buttonState = monitorBotaoLimpa(10000);

      if (buttonState == true && digitalRead(botaoLimpa) == LOW) {
        EEPROM.write(1, 0);
        EEPROM.commit();

        Serial.println(F("Cartao Mestre desvinculado do dispositivo"));
        Serial.println(F("Aperte reset para reprogramar o Cartao Mestre"));

        lcd.setCursor(0, 3);
        lcd.print("Mestre removido    ");

        while (1);
      }

      Serial.println(F("Desvinculo do Cartao Mestre cancelado"));
    }

    relogio();
  }
  while (!successRead);

  // Modo de programação/administração
  if (programMode) {
    if (verificaMestre(readCard)) {
      Serial.println(F("Leitura do Cartao Mestre"));
      Serial.println(F("Saindo do modo de programacao"));

      lcd.setCursor(0, 3);
      lcd.print("Saindo MODO ADMIN  ");

      delay(1000);

      bloqueio();
      programMode = false;

      delay(1000);
      return;
    }
    else {
      if (findID(readCard)) {
        Serial.println(F("Chip conhecido, removendo..."));
        deleteID(readCard);

        Serial.println(F("-----------------------------"));
        Serial.println(F("Leia um chip para adicionar ou remover da EEPROM"));

        lcd.setCursor(0, 3);
        lcd.print("  Cartao REMOVIDO  ");

        delay(1000);
      }
      else {
        Serial.println(F("Chip desconhecido, incluindo..."));
        writeID(readCard);

        Serial.println(F("-----------------------------"));
        Serial.println(F("Leia um chip para adicionar ou remover da EEPROM"));

        lcd.setCursor(0, 3);
        lcd.print(" Cartao ADICIONADO ");

        delay(1000);
      }
    }
  }

  // Modo normal
  else {
    if (verificaMestre(readCard)) {
      programMode = true;

      Serial.println(F("Ola Mestre - Modo de programacao iniciado"));

      lcd.setCursor(0, 3);
      lcd.print("     MODO ADMIN    ");

      uint8_t count = EEPROM.read(0);

      Serial.print(F("Existem "));
      Serial.print(count);
      Serial.println(F(" registro(s) na EEPROM"));

      Serial.println(F("Leia um chip para adicionar ou remover da EEPROM"));
      Serial.println(F("Leia o Cartao Mestre novamente para sair"));
      Serial.println(F("-----------------------------"));

      delay(1000);
    }
    else {
      if (findID(readCard)) {
        aux++;

        if (aux == 1) {
          desbloqueio();
        }
        else if (aux == 2) {
          bloqueio();
          aux = 0;
        }
      }
      else {
        lcd.setCursor(0, 3);
        lcd.print("   ACESSO NEGADO   ");

        delay(1000);

        bloqueio();
        aux = 0;
      }
    }
  }
}

void desbloqueio()
{
  lcd.setCursor(0, 3);
  lcd.print("Status: DESBLOQUEADA");
  digitalWrite(rele, HIGH);
}

void bloqueio()
{
  lcd.setCursor(0, 3);
  lcd.print("Status: BLOQUEADA   ");
  digitalWrite(rele, LOW);
}

void printTwoDigits(uint8_t value)
{
  if (value < 10) {
    lcd.print('0');
  }

  lcd.print(value);
}

void relogio()
{
  if (!rtcOk) {
    return;
  }

  DateTime now = rtc.now();

  h = now.hour();
  m = now.minute();
  s = now.second();
  dd = now.day();
  mm = now.month();

  lcd.setCursor(0, 1);

  printTwoDigits(now.day());
  lcd.print('/');
  printTwoDigits(now.month());
  lcd.print('/');
  lcd.print(now.year());
  lcd.print(' ');

  printTwoDigits(now.hour());
  lcd.print(':');
  printTwoDigits(now.minute());
  lcd.print(':');
  printTwoDigits(now.second());

  lcd.print(' ');
}

uint8_t getID()
{
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return 0;
  }

  if (!mfrc522.PICC_ReadCardSerial()) {
    return 0;
  }

  Serial.println(F("UID do chip lido:"));

  for (uint8_t i = 0; i < 4; i++) {
    readCard[i] = mfrc522.uid.uidByte[i];
    Serial.print(readCard[i], HEX);
  }

  Serial.println();

  mfrc522.PICC_HaltA();

  return 1;
}

void readID(uint8_t number)
{
  uint16_t start = (number * 4) + 2;

  for (uint8_t i = 0; i < 4; i++) {
    storedCard[i] = EEPROM.read(start + i);
  }
}

void writeID(byte a[])
{
  if (!findID(a)) {
    uint8_t num = EEPROM.read(0);
    uint16_t maxCards = (EEPROM.length() - 6) / 4;

    if (num >= maxCards) {
      Serial.println(F("Erro: limite de cartoes atingido na EEPROM"));

      lcd.setCursor(0, 3);
      lcd.print(" Limite atingido   ");

      return;
    }

    uint16_t start = (num * 4) + 6;

    num++;

    EEPROM.write(0, num);

    for (uint8_t j = 0; j < 4; j++) {
      EEPROM.write(start + j, a[j]);
    }

    EEPROM.commit();

    Serial.println(F("ID adicionado na EEPROM com sucesso"));
  }
  else {
    Serial.println(F("Erro: este chip ja esta cadastrado"));
  }
}

void deleteID(byte a[])
{
  if (!findID(a)) {
    Serial.println(F("Erro: chip nao encontrado na EEPROM"));
    return;
  }

  uint8_t num = EEPROM.read(0);
  uint8_t slot = findIDSLOT(a);

  if (slot == 0) {
    Serial.println(F("Erro: slot do chip nao encontrado"));
    return;
  }

  uint16_t start = (slot * 4) + 2;
  uint16_t looping = (num - slot) * 4;
  uint16_t j = 0;

  num--;

  EEPROM.write(0, num);

  for (j = 0; j < looping; j++) {
    EEPROM.write(start + j, EEPROM.read(start + 4 + j));
  }

  for (uint8_t k = 0; k < 4; k++) {
    EEPROM.write(start + j + k, 0);
  }

  EEPROM.commit();

  Serial.println(F("ID removido da EEPROM com sucesso"));
}

boolean checkTwo(byte a[], byte b[])
{
  bool hasValue = false;

  for (uint8_t k = 0; k < 4; k++) {
    if (a[k] != 0) {
      hasValue = true;
      break;
    }
  }

  if (!hasValue) {
    return false;
  }

  for (uint8_t k = 0; k < 4; k++) {
    if (a[k] != b[k]) {
      return false;
    }
  }

  return true;
}

uint8_t findIDSLOT(byte find[])
{
  uint8_t count = EEPROM.read(0);
  uint16_t maxCards = (EEPROM.length() - 6) / 4;

  if (count > maxCards) {
    count = maxCards;
  }

  for (uint8_t i = 1; i <= count; i++) {
    readID(i);

    if (checkTwo(find, storedCard)) {
      return i;
    }
  }

  return 0;
}

boolean findID(byte find[])
{
  uint8_t count = EEPROM.read(0);
  uint16_t maxCards = (EEPROM.length() - 6) / 4;

  if (count > maxCards) {
    count = maxCards;
  }

  for (uint8_t i = 1; i <= count; i++) {
    readID(i);

    if (checkTwo(find, storedCard)) {
      return true;
    }
  }

  return false;
}

boolean verificaMestre(byte test[])
{
  if (checkTwo(test, cartaoMestre)) {
    return true;
  }

  return false;
}

bool monitorBotaoLimpa(uint32_t interval)
{
  uint32_t startTime = millis();

  while (millis() - startTime < interval) {
    if (digitalRead(botaoLimpa) != LOW) {
      return false;
    }

    delay(50);
  }

  return true;
}