const int buttonPin = 2;
const int leds[] = {3, 4, 5, 6, 7, 8, 9, 10};
const int ledCount = 8;

const unsigned long ledDuration = 200;
const unsigned long ledGap = 20;
const unsigned long debounceDelay = 20;

bool running = false;
bool ledOn = false;

bool lastReading = HIGH;
bool stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;
unsigned long phaseStart = 0;

int currentLed = 0;

void setup()
{
    pinMode(buttonPin, INPUT_PULLUP);

    for (int i = 0; i < ledCount; i++)
    {
        pinMode(leds[i], OUTPUT);
        digitalWrite(leds[i], LOW);
    }
}

void loop()
{
    unsigned long now = millis();
    bool reading = digitalRead(buttonPin);

    // Restart debounce timer when the raw input changes
    if (reading != lastReading)
    {
        lastDebounceTime = now;
        lastReading = reading;
    }

    // Accept a new button state only after it remains stable
    if (now - lastDebounceTime >= debounceDelay)
    {
        if (reading != stableButtonState)
        {
            stableButtonState = reading;

            // Toggle only on a press
            if (stableButtonState == LOW)
            {
                running = !running;

                if (running)
                {
                    currentLed = 0;
                    ledOn = true;
                    digitalWrite(leds[currentLed], HIGH);
                    phaseStart = now;
                }
                else
                {
                    stopWave();
                }
            }
        }
    }

    // Update the wave only when running
    if (running)
    {
        if (ledOn && now - phaseStart >= ledDuration)
        {
            digitalWrite(leds[currentLed], LOW);
            ledOn = false;
            phaseStart = now;
        }
        else if (!ledOn && now - phaseStart >= ledGap)
        {
            currentLed = (currentLed + 1) % ledCount;
            digitalWrite(leds[currentLed], HIGH);
            ledOn = true;
            phaseStart = now;
        }
    }
}

void stopWave()
{
    running = false;
    ledOn = false;

    for (int i = 0; i < ledCount; i++)
    {
        digitalWrite(leds[i], LOW);
    }
}