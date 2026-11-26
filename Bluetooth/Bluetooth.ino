#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

int position = 0;
unsigned long lastReceived = 0;
bool newMessage = true;

void setup()
{
    Serial.begin(115200);

    lcd.begin(16, 2);
    lcd.clear();
    lcd.print("Bluetooth ready");
}

void loop()
{
    while (Serial.available() > 0)
    {  
        char received = Serial.read();

        if(newMessage)
        {
            lcd.clear();
            position = 0;
            newMessage = false;
        }

        // doesnt work in current
        // Ignore carriage return
        if (received == '\r')
            continue;

        // Display only the first 32 characters
        if (position < 32)
        {
            int row = position / 10;
            int column = position % 10;

            lcd.setCursor(column, row);
            lcd.print(received);

            position++;
        }
        lastReceived = millis();
    }
    if (!newMessage && millis() - lastReceived > 200)
    {
        newMessage = true;
    }
}