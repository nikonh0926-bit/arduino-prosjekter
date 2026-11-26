
const int dataPin  = 11;
const int clockPin = 12;
const int latchPin = 8;

const int check = 2;
const int left = 3;
const int right = 4;

int player = 1;
int randomNumber;

int upperBound = 64;
int lowerBound = 1;

bool press = false;
bool gameFinished = false;

// Physical position -> shift register bit
const byte rowMap[8] = {0, 1, 2, 3, 4, 5, 6, 7};
const byte colMap[8] = {0, 1, 2, 3, 4, 5, 6, 7};

void setup()
{
    pinMode(dataPin, OUTPUT);
    pinMode(clockPin, OUTPUT);
    pinMode(latchPin, OUTPUT);

    pinMode(check, INPUT_PULLUP);
    pinMode(left, INPUT_PULLUP);
    pinMode(right, INPUT_PULLUP);

    randomSeed(analogRead(A0));

    randomNumber = random(1, 65);

    Serial.begin(9600);

    showPlayer();
}

void setMatrix(byte rows, byte columns)
{
    digitalWrite(latchPin, LOW);

    shiftOut(dataPin, clockPin, MSBFIRST, columns);
    shiftOut(dataPin, clockPin, MSBFIRST, rows);

    digitalWrite(latchPin, HIGH);
}


// Display all LEDs between lowerBound and upperBound,
// excluding the player's current position.
void showPlayer()
{
    static byte currentRow = 0;

    byte rowPattern = 1 << rowMap[currentRow];
    byte colPattern = 0xFF;

    for (int col = 0; col < 8; col++)
    {
        int position = (currentRow * 8) + col + 1;

        if (position >= lowerBound &&
            position <= upperBound &&
            position != player)
        {
            colPattern &= ~(1 << colMap[col]);
        }
    }

    setMatrix(rowPattern, colPattern);

    currentRow++;

    if (currentRow >= 8)
        currentRow = 0;
}
/*
// Translate player number into matrix coordinates
void showPlayer()
{
    int row = (player - 1) / 8;
    int col = (player - 1) % 8;

    byte rowPattern = 1 << rowMap[row];
    byte colPattern = ~(1 << colMap[col]);

    setMatrix(rowPattern, colPattern);
}*/

void loop()
{
    while (gameFinished)
    {
        setMatrix(B01010101, B01010101);
        lowerBound = 1;
        upperBound = 64;
        player = 1;
        delay(1000);
        press = false;
        if (digitalRead(check) == LOW && !press)
        {
            press = true;
            gameFinished = false;
        }
    }
        

    // Player movement
    if (digitalRead(left) == LOW && !press)
    {
        player--;
        press = true;      
    }
    else if (digitalRead(right) == LOW && !press)
    {
        player++;
        press = true;
    }
    else if (digitalRead(check) == LOW && !press)
    {
        press = true;

        if (player == randomNumber)
        {
            winCondition();
        }
        else
        {
            failCondition();
        }
    }

    // Release button lock
    if (digitalRead(left) == HIGH &&
        digitalRead(right) == HIGH &&
        digitalRead(check) == HIGH)
    {
        press = false;
    }

    // Player boundaries
    if (player > upperBound)
        player = lowerBound;

    else if (player < lowerBound)
        player = upperBound;

    // Update display
    showPlayer();
}

void winCondition()
{
    Serial.println("YOU WIN!");
    gameFinished = true;
}

void failCondition()
{
    Serial.println("Wrong pixel! Try again.");

    if(player < randomNumber)
    {
        lowerBound = player;
    }
    else if(player > randomNumber)
    {
        upperBound = player;
    }
}
