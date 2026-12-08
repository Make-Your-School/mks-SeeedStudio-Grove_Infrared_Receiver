# Infrarot Lichtschranke

> **Hinweis:** dieses Beispiel wurde noch nicht mit dem Infrarot Sender und Empfänger von Grove getestet.

Sender und Empfänger bilden eine Lichtschranke: du siehst, ob etwas dazwischen ist.

Du brauchst den [Infrarot Sender](/part/mks-SeeedStudio-Grove_Infrared_Emitter/), den
Infrarot Empfänger und einen Arduino UNO R3. Mit dem UNO R4 funktioniert das Beispiel nicht.

- schließe den Infrarot Empfänger an Pin D2 auf dem Grove Shield an
- schließe den Infrarot Sender an Pin D9 auf dem Grove Shield an
- richte beide so aus, dass sie sich direkt ansehen
- lade den Beispiel-Code auf den Arduino
- halte deine Hand dazwischen - die eingebaute LED leuchtet

Du brauchst keine zusätzliche Library.

## Wenn die Schranke nicht auslöst

Das Infrarot Licht kann von Wänden oder dem Tisch zurückgeworfen werden und so am Hindernis vorbei
zum Empfänger kommen. Stecke ein kurzes Röhrchen (z.B. aus schwarzem Papier) auf den Sender oder
vergrößere den Abstand zu hellen Flächen.

## Serieller Monitor

- öffne den Seriellen Monitor
- stelle die Geschwindigkeit auf 115200 ein
- bei jeder Änderung erscheint `Lichtschranke unterbrochen` oder `Lichtschranke frei`
