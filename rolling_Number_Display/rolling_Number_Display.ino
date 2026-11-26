const int leds[] = {3, 4, 5, 6, 7, 8, 9, 10};
const int ledCount = 8;

const int off[] = {0, 0, 0, 0, 0, 0, 0, 0};

const int sequence[10][8] = {
    {1, 1, 1, 1, 1, 1, 0, 0}, // 0
    {0, 1, 1, 0, 0, 0, 0, 0}, // 1
    {1, 1, 0, 1, 1, 0, 1, 0}, // 2
    {1, 1, 1, 1, 0, 0, 1, 0}, // 3
    {0, 1, 1, 0, 0, 1, 1, 0}, // 4
    {1, 0, 1, 1, 0, 1, 1, 0}, // 5
    {1, 0, 1, 1, 1, 1, 1, 1}, // 6
    {1, 1, 1, 0, 0, 0, 0, 0}, // 7
    {1, 1, 1, 1, 1, 1, 1, 0}, // 8
    {1, 1, 1, 0, 0, 1, 1, 1}  // 9
};



void setup() 
{
  Serial.begin(9600);
  pinMode(2, INPUT_PULLUP);
  
  // put your setup code here, to run once:
  for (int i = 0; i < ledCount; i++)
    {
        pinMode(leds[i], OUTPUT);
        digitalWrite(leds[i], LOW);
    }
}

int sequencer = 0;

bool press = false;



void loop() 
{
  if(digitalRead(2) == LOW && !press)
  {
    press = true;
    sequencer++;
    Serial.print(sequencer);
  }
  if(sequencer == 10)
  {
    sequencer = 0;
  }
  display(sequence[sequencer]);
  if(digitalRead(2) != LOW && press)
  {
    press = false;
  }
  
}

void display(int numbers[])
{
  for(int i = 0; i < ledCount; i++)
  {
    if(numbers[i] == 1)
    {
      digitalWrite(leds[i], HIGH);
    }
    else if(numbers[i] == 0)
    {
      digitalWrite(leds[i], LOW);
    }
  }
}
