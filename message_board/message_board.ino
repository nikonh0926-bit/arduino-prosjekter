#include <LiquidCrystal.h>

// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const char* sequences[6][2] =
{
{"Gone Pissing", "BRB"},
{"Gone Shidding", "BRB"},
{"Please Leave", "Am busy  UwU"},
{"im ready for", "your stupdity"},
{"Do not disturb", "Gayming in progress"},
{"notices bulge", "UwU whats this"}
};

void setup()
{
  pinMode(13, INPUT_PULLUP);
    lcd.begin(16, 2);

    lcd.setCursor(0, 0);
    lcd.print("Start Program");

    lcd.setCursor(0, 1);
    lcd.print("press button");
}

int sequencer = 0;
bool press = false;

void loop()
{
  
  if(digitalRead(13) == LOW && !press)
  {
    sequencer++;
    if(sequencer == 6)
    {
      sequencer = 0;
    }
    press = true;
    UpdateDisplay(sequencer);
  }
  if(digitalRead(13) != LOW && press)
  {
    press = false;
  }
}

void UpdateDisplay(int sequence)
{
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(sequences[sequence][0]);

  lcd.setCursor(0, 1);
  lcd.print(sequences[sequence][1]);
}
