#include <Keypad.h>
#include <Stepper.h>

// ---------------- STEPPER MOTOR ----------------
// 28BYJ-48 = 2048 steps for 360°

const int stepsPerRevolution = 2048;

// 90° rotation
const int quarterTurn = stepsPerRevolution / 4; // 512 steps

// Stepper Pins
// IN1 -> 10
// IN2 -> 11
// IN3 -> 12
// IN4 -> 13

Stepper myStepper(stepsPerRevolution, 10, 12, 11, 13);

// ---------------- PASSWORD ----------------

String correctPassword = "1234";
String enteredPassword = "";
String newPassword = "";

// ---------------- LEDs ----------------

// Blue LED = Door Open
int blueLED = A0;

// Red LED = Door Locked
int redLED = A1;

// ---------------- KEYPAD ----------------

const byte ROWS = 4;
const byte COLS = 3;

char keys[ROWS][COLS] =
{
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};

// Row Pins
byte rowPins[ROWS] = {9, 8, 7, 6};

// Column Pins
byte colPins[COLS] = {5, 4, 3};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ---------------- DOOR STATUS ----------------

bool doorOpen = false;

// Password Reset Mode
bool resetMode = false;

// ---------------- SETUP ----------------

void setup()
{
  Serial.begin(9600);

  pinMode(blueLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  myStepper.setSpeed(10);

  // Initially LOCKED
  digitalWrite(redLED, HIGH);
  digitalWrite(blueLED, LOW);

  Serial.println("SMART DOOR LOCK SYSTEM");
  Serial.println("DOOR STATUS : LOCKED");
  Serial.println("ENTER PASSWORD:");
}

// ---------------- LOOP ----------------

void loop()
{
  char key = keypad.getKey();

  if (key)
  {
    Serial.print(key);

    // ---------------- ENTER RESET MODE ----------------
    // Press * to reset password
    if (key == '*')
    {
      resetMode = true;
      newPassword = "";

      Serial.println();
      Serial.println("RESET MODE ACTIVATED");
      Serial.println("ENTER NEW PASSWORD THEN PRESS #");
    }

    // ---------------- SAVE NEW PASSWORD ----------------
    else if (key == '#' && resetMode)
    {
      Serial.println();

      if (newPassword.length() > 0)
      {
        correctPassword = newPassword;

        Serial.println("PASSWORD CHANGED SUCCESSFULLY");
        Serial.print("NEW PASSWORD: ");
        Serial.println(correctPassword);

        // Blink Blue LED
        for (int i = 0; i < 3; i++)
        {
          digitalWrite(blueLED, HIGH);
          delay(200);

          digitalWrite(blueLED, LOW);
          delay(200);
        }

        // Locked state
        digitalWrite(redLED, HIGH);
      }

      else
      {
        Serial.println("PASSWORD NOT CHANGED");
      }

      resetMode = false;
      enteredPassword = "";

      Serial.println("ENTER PASSWORD:");
    }

    // ---------------- CHECK PASSWORD ----------------
    else if (key == '#' && !resetMode)
    {
      Serial.println();

      // CORRECT PASSWORD
      if (enteredPassword == correctPassword)
      {
        Serial.println("ACCESS GRANTED");
        Serial.println("DOOR OPENING...");

        if (!doorOpen)
        {
          // Unlock indication
          digitalWrite(redLED, LOW);
          digitalWrite(blueLED, HIGH);

          // Rotate 90° Forward
          myStepper.step(quarterTurn);

          doorOpen = true;

          Serial.println("DOOR OPEN");

          // Door remains open for 3 seconds
          delay(3000);

          Serial.println("DOOR CLOSING...");

          // Rotate 90° Backward
          myStepper.step(-quarterTurn);

          // Lock indication
          digitalWrite(blueLED, LOW);
          digitalWrite(redLED, HIGH);

          doorOpen = false;

          Serial.println("DOOR LOCKED");
        }
      }

      // WRONG PASSWORD
      else
      {
        Serial.println("WRONG PASSWORD");
        Serial.println("ACCESS DENIED");

        // Rapid Red LED Blinking
        for (int i = 0; i < 15; i++)
        {
          digitalWrite(redLED, LOW);
          delay(80);

          digitalWrite(redLED, HIGH);
          delay(80);
        }

        digitalWrite(redLED, HIGH);
      }

      // Clear entered password
      enteredPassword = "";

      Serial.println("ENTER PASSWORD:");
    }

    // ---------------- STORE PASSWORD ----------------
    else
    {
      if (resetMode)
      {
        newPassword += key;
      }
      else
      {
        enteredPassword += key;
      }
    }
  }
}