const int redPin    = 4; // Hardware Timer1 Interrupt (500 ms)
const int yellowPin = 5; // millis() timer (200 ms)
const int greenPin  = 6; // millis() timer (1000 ms)
const int buzzerPin = 8; // millis() non-blocking melody (350 ms per note)

// Intervals (in milliseconds)
const unsigned long yellowInterval = 200;
const unsigned long greenInterval  = 700;
const unsigned long noteInterval   = 350;

unsigned long prevYellowMillis = 0;
unsigned long prevGreenMillis  = 0;
unsigned long prevNoteMillis   = 0;

bool yellowState = LOW;
bool greenState  = LOW;
volatile bool redState = LOW;

// Melody frequencies in Hz (C5, E5, G5, C6, pause)
const int melody[] = {523, 659, 784, 1047, 0};
const int totalNotes = 5;
int currentNote = 0;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  // Configure Hardware Timer1 for a 500 ms interrupt (2 Hz)
  noInterrupts();
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1  = 0;
  OCR1A  = 7812;                        // (16,000,000 / (1024 * 2)) - 1
  TCCR1B |= (1 << WGM12);               // CTC mode
  TCCR1B |= (1 << CS12) | (1 << CS10);  // 1024 prescaler
  TIMSK1 |= (1 << OCIE1A);              // Enable Timer1 compare interrupt
  interrupts();
}

// Hardware Timer1 ISR (toggles Red LED every 500 ms)
ISR(TIMER1_COMPA_vect) {
  redState = !redState;
  digitalWrite(redPin, redState);
}

void loop() {
  unsigned long currentMillis = millis();

  // Task 1: Yellow/Blue LED blinks every 200 ms
  if (currentMillis - prevYellowMillis >= yellowInterval) {
    prevYellowMillis = currentMillis;
    yellowState = !yellowState;
    digitalWrite(yellowPin, yellowState);
  }

  // Task 2: Green LED blinks every 1000 ms
  if (currentMillis - prevGreenMillis >= greenInterval) {
    prevGreenMillis = currentMillis;
    greenState = !greenState;
    digitalWrite(greenPin, greenState);
  }

  // Task 3: Buzzer steps through the melody every 350 ms
  if (currentMillis - prevNoteMillis >= noteInterval) {
    prevNoteMillis = currentMillis;

    if (melody[currentNote] == 0) {
      noTone(buzzerPin); // Brief rest at the end of the phrase
    } else {
      tone(buzzerPin, melody[currentNote]);
    }

    currentNote = (currentNote + 1) % totalNotes;
  }
}