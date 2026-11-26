
const int up = 2;
const int down = 3;

const int ledUp[] = {7, 8, 9};
const int ledDown[] = {4, 5, 6};

void setup() 
{
  pinMode(up, INPUT_PULLUP);
  pinMode(down, INPUT_PULLUP);

  for(int i = 0; i < 3; i++)
  {
    pinMode(ledUp[i], OUTPUT);
  }
  digitalWrite(ledUp[0], HIGH);
  for(int i = 0; i < 3; i++)
  {
    pinMode(ledDown[i], OUTPUT);
  }
  digitalWrite(ledDown[0], HIGH);
}

bool oldStart = false;
bool goingUp = false;
bool goingDown = false;

void loop() 
{
   if (!goingUp)
    {
        if (digitalRead(up) == LOW && !oldStart)
        {
            oldStart = true;
            goingDown = BringDown(ledDown);
            goingUp = Rising(ledUp);
        }
    }

    if (!goingDown)
    {
        if (digitalRead(down) == LOW && !oldStart)
        {
            oldStart = true;
            goingUp = BringDown(ledUp);
            goingDown = Rising(ledDown);
        }
    }

    if (digitalRead(up) == HIGH && digitalRead(down) == HIGH)
    {
        oldStart = false;
    }
}

bool Rising(int led[3])
{
  delay(1000);
  digitalWrite(led[1], HIGH);
  delay(1000);
  digitalWrite(led[0], LOW);
  digitalWrite(led[1], LOW);
  digitalWrite(led[2], HIGH);

  return true;
}
bool BringDown(int led[3])
{
  delay(1000);
  digitalWrite(led[2], LOW);
  digitalWrite(led[1], HIGH);
  delay(1000);
  digitalWrite(led[1], LOW);
  digitalWrite(led[0], HIGH);

  return false;
}