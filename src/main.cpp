#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Keypad.h>
#include <string.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C
#define BUZZER_PIN 10
#define SIZE 7

const unsigned long BOMB_TIME_MS = 40000;
unsigned int sec = 40;
unsigned long lastSecond = 0;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

char data[SIZE] = {'-', '-', '-', '-', '-', '-', '-'};
const char SECRET[SIZE + 1] = {'7', '3', '5', '5', '6', '0', '8'};
int currentIndex = 0;

bool bomb = false;
unsigned long plantTime = 0;
unsigned long lastBeep = 0;

void displayNumbers()
{
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(22, 24);
    for (int i = 0; i < SIZE; i++)
        display.print(data[i]);
    display.display();
}

void resetInput()
{
    currentIndex = 0;
    for (int i = 0; i < SIZE; i++)
        data[i] = '-';
}
void displayCountdown(int sec)
{
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(22, 8);
    display.print("BOMB PLANTED");
    display.setTextSize(3);
    display.setCursor(46, 32);
    display.print(sec);
    display.display();
}

void passwordCS2()
{
    if (strncmp(data, SECRET, SIZE) == 0)
    {
        bomb = true;
        plantTime = millis();
        lastBeep = plantTime;
        lastSecond = plantTime;
        displayCountdown(sec);
    }
    else
    {
        resetInput();
        displayNumbers();
        tone(BUZZER_PIN, 1500, 500);
    }
}

void bombTick()
{
    unsigned long now = millis();
    unsigned long elapsed = now - plantTime;

    if (elapsed >= BOMB_TIME_MS)
    {
        display.clearDisplay();
        display.setTextSize(3);
        display.setCursor(22, 20);
        display.print("BOOM!");
        display.display();
        tone(BUZZER_PIN, 300, 1500);
        delay(3000);
        bomb = false;
        resetInput();
        displayNumbers();
        sec = 40;
        return;
    }

    unsigned long remaining = BOMB_TIME_MS - elapsed;
    unsigned long beepInterval = 100 + remaining / 50;

    if (now - lastBeep >= beepInterval)
    {
        lastBeep = now;
        tone(BUZZER_PIN, 5000, 50);
    }
    if (now - lastSecond >= 1000)
    {
        lastSecond += 1000;
        if (sec > 0)
            sec--;
        displayCountdown(sec);
    }
}
void bombDefuse()
{
    bomb = false;
    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(22, 24);
    display.print("DEFUSED");
    display.display();
    tone(BUZZER_PIN, 3000, 500);
    delay(1000);
    tone(BUZZER_PIN, 3000, 500);
    sec=40;
    resetInput();
    displayNumbers();
}
void keypadEvent(char key)
{
    if (bomb && key == '#' && keypad.getState() == HOLD)
        bombDefuse();
}

void setup()
{
    Serial.begin(9600);

    if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS))
    {
        Serial.println("OLED не знайдено");
        while (true)
            ;
    }
    keypad.setHoldTime(5000);
    keypad.addEventListener(keypadEvent);

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("Hello, OLED!");
    display.display();
    delay(2000);
    displayNumbers();
}

void loop()
{
    char key = keypad.getKey();

    if (bomb)
    {
        bombTick();
        if (key == '#' && keypad.getState() == HOLD)
        {
            bombDefuse();
        }
        return;
    }

    if (key >= '0' && key <= '9')
    {
        data[currentIndex] = key;
        currentIndex++;
        displayNumbers();

        if (currentIndex == SIZE)
        {
            passwordCS2();
            resetInput();
        }
    }
}
// #include <Keypad.h>

// const byte ROWS = 4;  //four rows
// const byte COLS = 4;  //four columns

// char keys[ROWS][COLS] = {
//   { '1', '2', '3', 'A' },
//   { '4', '5', '6', 'B' },
//   { '7', '8', '9', 'C' },
//   { '*', '0', '#', 'D' }
// };

// byte rowPins[ROWS] = { 9, 8, 7, 6 };  //connect to the row pinouts of the keypad
// byte colPins[COLS] = { 5, 4, 3, 2 };  //connect to the column pinouts of the keypad

// //Create an object of keypad
// Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// void setup() {
//   Serial.begin(9600);
// }

// void loop() {
//   char key = keypad.getKey();  // Read the key

//   // Print if key pressed
//   if (key) {
//     Serial.print("Key Pressed : ");
//     Serial.println(key);
//   }
// }