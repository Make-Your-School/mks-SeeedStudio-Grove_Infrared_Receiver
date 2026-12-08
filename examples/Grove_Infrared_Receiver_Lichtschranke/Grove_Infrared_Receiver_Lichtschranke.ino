// Beispiel für eine Lichtschranke mit Infrarot Sender und Empfänger.
// für eine Anleitung schaue in die readme.md Datei.

// Autor: Stefan Krüger (s-light)
// der Sender basiert auf einem Beispiel von Nick Gammon (24.09.2012):
// https://forum.arduino.cc/t/how-to-create-a-38-khz-pulse-with-arduino-using-timer-or-pwm/100217/44
// Datenblatt zum Empfänger TSOP4438: https://www.vishay.com/docs/82459/tsop48.pdf

// dieses Beispiel nutzt die Timer des ATmega328: nur für den Arduino UNO R3

// Pin, an dem der Infrarot Empfänger angeschlossen ist
const int empfaengerPin = 2;
// Pin, an dem der Infrarot Sender angeschlossen ist.
// nicht änderbar: nur an diesem Pin kann Timer 1 das Signal erzeugen
const int senderPin = 9;
// die eingebaute LED des Arduino
const int ledPin = LED_BUILTIN;

// so lange muss das Signal fehlen, bis die Schranke als unterbrochen gilt
// (in Millisekunden)
const unsigned long ausfallZeit = 10;

// wann kam zuletzt ein Signal an?
unsigned long letzterEmpfang = 0;
// war die Schranke beim letzten Mal unterbrochen?
bool warUnterbrochen = false;

void setup() {
    delay(500);
    Serial.begin(115200);
    unsigned long startZeit = millis();
    while ((!Serial) && ((millis() - startZeit) < 6000)) {
        // warte bis der computer sich mit dem Arduino Seriell verbunden hat.
        // oder mache nach über 6s warten ohne Verbindung weiter.
        1;
    }
    delay(500);
    Serial.println("Grove_Infrared_Receiver_Lichtschranke.ino");

    // der Empfänger ist ein Eingang, die LED ein Ausgang
    pinMode(empfaengerPin, INPUT);
    pinMode(ledPin, OUTPUT);
    starteSender();
}

void loop() {
    // der Empfänger gibt LOW aus, solange er das Infrarot Signal sieht
    if (digitalRead(empfaengerPin) == LOW) {
        letzterEmpfang = millis();
    }

    // der Sender macht ständig kurze Pausen.
    // erst wenn länger nichts ankommt, ist etwas im Weg
    bool istUnterbrochen = (millis() - letzterEmpfang) > ausfallZeit;
    digitalWrite(ledPin, istUnterbrochen);

    // nur Änderungen im Seriellen Monitor anzeigen
    if (istUnterbrochen != warUnterbrochen) {
        if (istUnterbrochen) {
            Serial.println("Lichtschranke unterbrochen");
        } else {
            Serial.println("Lichtschranke frei");
        }
        warUnterbrochen = istUnterbrochen;
    }
}

// ----------------------------------------------------------------------------
// Sender
// ab hier musst du nichts ändern.
//
// der Empfänger reagiert nur auf Infrarot Licht, das 38000 mal pro Sekunde
// blinkt (38 kHz). Dauerlicht blendet er aus. Deshalb senden wir kurze Pakete:
// 1,28ms Signal, 1,28ms Pause. Das erledigen zwei Timer im Hintergrund.

void starteSender() {
    pinMode(senderPin, OUTPUT);
    digitalWrite(senderPin, LOW);

    // Timer 1: erzeugt die 38 kHz am senderPin
    // CTC Modus, ohne Vorteiler, Pin bei jedem Durchlauf umschalten
    TCCR1A = bit(COM1A0);
    TCCR1B = bit(WGM12) | bit(CS10);
    OCR1A = (F_CPU / 38000L / 2) - 1;

    // Timer 2: schaltet die Pakete ein und aus
    // Fast PWM bis OCR2A, Vorteiler 256: alle 1,28ms ein Interrupt
    TCCR2A = bit(WGM21) | bit(WGM20);
    TCCR2B = bit(WGM22) | bit(CS22) | bit(CS21);
    OCR2A = ((F_CPU / 256L) / 781L) - 1;
    TIMSK2 = bit(OCIE2A);
}

// diese Funktion wird von Timer 2 automatisch aufgerufen
ISR(TIMER2_COMPA_vect) {
    static bool sendetGerade = false;
    sendetGerade = !sendetGerade;
    if (sendetGerade) {
        // verbinde Timer 1 mit dem Pin
        TCCR1A |= bit(COM1A0);
    } else {
        // trenne Timer 1 vom Pin und schalte die LED sicher aus
        TCCR1A &= ~bit(COM1A0);
        digitalWrite(senderPin, LOW);
    }
}
