# OpenSoar - Unterschiede zu XCSoar

*English version: see `OpenSoar-AddOn.md`.*

OpenSoar ist XCSoar plus ein kleiner Stapel von Erweiterungen.  Diese
Datei ist die vollständige, aktuelle Liste dieser Unterschiede - was
hier nicht steht, verhält sich exakt wie XCSoar.

Hausregel: Sobald einer dieser Punkte in XCSoar übernommen wird, ist
er kein Add-on mehr und wird aus dieser Liste ENTFERNT.  Punkte mit
`[upstream PR]` sind bereits bei XCSoar eingereicht und werden die
Liste voraussichtlich verlassen.

Diese Fassung der Liste gehört zu OpenSoar 7.47.27, das auf XCSoar
7.47 aufbaut.

## Zusätzliche Treiber

| Treiber | Hersteller | Anmerkung |
|:------- |:---------- |:--------- |
| **SteFly RemoteStick** | SteFly | Knüppel-Fernbedienung; automatische Erkennung (USB 1209:8500) auf einem eigenen Geräte-Slot - belegt nie einen der frei konfigurierbaren Ports; Manage-Dialog mit Tastenbelegung, Doppelklick- und Langdruck-Zeit, Mausschritt, Geräteinformation und Neustart |
| **SteFly RotaryPanel** | SteFly | Drehknopf-Bedienpanel; automatische Erkennung (USB 1209:8502) auf einem eigenen Geräte-Slot wie der RemoteStick, nicht editierbar; derselbe Manage-Dialog wie beim RemoteStick |
| **Anemoi** | RS-Flight | Echtzeit-Windmessung |
| **Becker AR62xx** | Becker | Funkgeräte-Treiber |
| **FreeVario** | Blaubart | FreeVario-Protokoll |

## Branding und Bedienoberfläche

* OpenSoar-Name, -Logos und -Icons; der Startbildschirm zeigt die
  vollständige Versionsnummer deutlich an, das Logo wird auch auf
  schmalen Bildschirmen scharf gezeichnet, und die weißen Titel tragen
  eine helle Versionsnummer
* Testversionen (vX.Y.Z.tN) bauen die rote "Testing"-Variante
  inklusive roter Programm-Icons - eine Testinstallation ist auf
  einen Blick erkennbar; Releases sind grün
* der "Was ist neu"-Schnelleinstieg erscheint nur, wenn sich die
  zugrunde liegende XCSoar-Basisversion (Major.Minor) ändert, nicht
  bei jedem OpenSoar-Update, und zeigt die OpenSoar-Neuigkeiten des
  Release
* die Über-Seite nennt OpenSoar und seine Webseite, zeigt das
  Sponsor-Logo neben dem OpenSoar-Logo und enthält die OpenSoar-News
  als eigene Seite

## Start und Beenden

* der Profildialog ist der Startbildschirm: er erscheint immer, mit
  einstellbarem Countdown ("Start-Timeout"); jede Eingabe stoppt den
  Countdown, Null wartet auf den Benutzer; `-profile=X` wählt X vor
* die Fliegen/Simulator-Frage erscheint nur mit der Kommandozeilen-
  Option `-ask` (`-simulator` funktioniert wie bisher)
* ein Dialog zum Beenden: Beenden / Neu starten / Gerät neu starten /
  Ausschalten - jeweils nur, wo das Ziel es wirklich kann (Android:
  Beenden und Neu starten; Kobo und OpenVario: alle vier; Desktop:
  Beenden und Neu starten); auf dem OpenVario steht Ausschalten vorn,
  und die Tasten Q und X öffnen den Dialog auf Beenden bzw.
  Ausschalten
* überall, wo XCSoar zum manuellen Beenden und Neustarten auffordert,
  bietet OpenSoar den internen Neustart direkt an
* eine geräteweite Systemeinstellung stellt das XCSoar-Verhalten
  wieder her, für alle, die es lieber so haben

## Geräteeinstellungen außerhalb des Profils

* Systemeinstellungen (XCSoar-Verhalten, Geräte im Profil,
  Display-Auflösung des Geräts, Testversionen) liegen in einer Datei
  außerhalb des Datenordners - sie gehören zum Gerät, nicht zum
  Profil, und wandern nicht mit, wenn der Datenordner auf ein anderes
  Gerät kopiert wird; dieselbe Seite zeigt das verwendete Profil und
  öffnet die Profilliste
* die NMEA-Geräte und ihre Ports liegen in `device_ports.xcd`, einer
  JSON-Datei mit nur den Nicht-Standard-Feldern; eine alte
  key=value-Datei wird automatisch umgewandelt; ein Schalter stellt
  pro Gerät den XCSoar-Weg (Ports im Profil) wieder her
* auf dem OpenVario liegen diese Dateien auf der Datenpartition, ein
  Firmware-Upgrade behält sie also
* der Cache (Kartenkacheln, Wetterdateien) liegt außerhalb des
  Datenordners (`~/data/.cache/OpenSoar` auf dem OpenVario, der
  XDG-Cache-Ordner unter Linux)

## OpenVario

* die Systemfunktionen sind eine Konfigurationsseite, System >
  OpenVario, statt eines eigenen Menüs und des separaten
  OpenVarioBaseMenu; WLAN und Datenübertragung nutzen die normalen
  XCSoar-Seiten `[upstream PR]`:
  - welches Programm das Image nach dem Booten startet (XCSoar oder
    OpenSoar)
  - das laufende Image und das Firmware-Upgrade aus dem
    Download-Verzeichnis oder von einem USB-Stick, mit Download,
    Löschen und einem Filter für die Hardware des Geräts
  - sensord und variod als Haken-Felder mit dem Namen des Dienstes
    ("Vario data and sound (variod)": variod reicht auch die
    Sensordaten an das Programm weiter, das Abschalten fragt deshalb
    nach), Sensor-Kalibrierung
* Setup > Screen dreht das Display und setzt die Helligkeit schon
  beim Ändern der Zeile, kalibriert den Touchscreen und behält die
  Ausrichtung über einen Neustart; ein Schalter "Touchscreen" sagt
  dem Programm, ob ein Touch-Panel angeschlossen ist; der SSH-Server
  ist ein Schalter unter Setup > Netzwerk
* die Konfigurationsgruppe OpenVario ist zurück, für alle, die die
  Geräteeinstellungen dort suchen, mit den Seiten System (die Seite
  oben, mit einer Schaltfläche für das Firmware-Upgrade), Netzwerk und
  Dateiübertragung; jede Schaltfläche ruft dieselbe Funktion auf wie
  ihr Gegenstück an anderer Stelle.  Unter Dateiübertragung liegen die
  Sicherung und Wiederherstellung des Systems auf einen USB-Stick: die
  zu kopierenden Ordner der Datenpartition werden mit ihrer Größe
  ausgewählt, der freie Platz auf dem Stick wird angezeigt und
  geprüft, der Fortschritt wird angezeigt; auch Sticks ohne
  Partitionstabelle werden gefunden.  Dazu wiederholt die Seite
  Flug-Export, Daten-Import und Sicherungs-Manager der Datenverwaltung
* eigene Tasten-, Menü- und Gestenbelegung für das OpenVario, in
  Eingabedateien nach Themen; das Menü "Audio / MC" trägt den
  STF-Schalter und den MacCready-Wert
* immer nur ein Vario-Ton, vom Programm oder von variod (siehe
  Audio); die 99 m/s, die sensord ohne Sensoren meldet, gelten als
  kein Vario und schalten variod stumm

## Karte

* Web-Mercator-Projektion mit den Kachel-Zoomstufen als Zoomschritte
  (der Kartentitel zeigt die Stufe), so dass Rasterkacheln pixelgenau
  erscheinen und die Topographie nicht mehr gegen Wegpunkte und
  Lufträume verrutscht
* eine Grundkarte pro Seite: Gelände und Topographie, nur
  Topographie, ein leerer Hintergrund oder OpenStreetMap-Kacheln, die
  im Cache bleiben
* Topographie, Lufträume und ihre Beschriftungen kommen aus
  zwischengespeicherten Ebenen und werden nur neu gezeichnet, wenn
  sich die Ansicht ändert - viel schneller bei großen Maßstäben,
  wodurch die Zoom-Grenze für die Mali-400-GPU überflüssig wurde
* der Luftraum-Füllmodus "Dünne Linien": Umrisse ein Pixel breit (auf
  dem OpenVario etwas breiter), gefüllt werden die Lufträume, die
  warnen oder in denen sich das Flugzeug befindet
* ein Tipp auf den Endanflugbalken öffnet die Flugeinstellungen, die
  mit dem MacCready-Wert beginnen
* Wetter- und Kartenüberlagerungen nehmen ihre Kachelstufe von der
  Karte; das Flugmodus-Symbol behält eine physische Mindestgröße

## Gleitrechner

* ein Start beginnt einen neuen Flugweg und Wettbewerb, ein
  Wiederstart zählt den Flug davor also nicht mehr mit
* ein kurzer Zeitsprung zurück in den Daten eines Loggers beendet
  den Flug nicht mehr, und die Ausklinkung wird erst 100 m über dem
  Start gesucht

## Eingabe und Schnellmenü

* mehrere Eingabe-Event-Dateien, gelesen in der Reihenfolge ihrer
  Namen, ein Thema pro Datei, auf XCSoars unveränderter default.xci
* der Schnellmenü-Stil "Dynamisch": eine eigene Liste vor dem Flug,
  im Flug und nach der Landung, die Start und Landung folgt; so viele
  Spalten wie passen, jede Schaltfläche an ihrem Platz; die
  Kartenanzeige-Schalter im Dialog "Kartenanzeige"
* der STF-Schalter: die Tasten S (Sollfahrt), V (Vario) und T
  (Umschalten) des Steuerknüppels setzen das Audio-Vario in diesen
  Modus und geben ihn an ein Larus oder FreeVario weiter; XCSoars
  Tasten S und T für die Textgröße sind in OpenSoar D und U; der
  Schalter hat auch eine Schaltfläche im Menü
* das Schnellmenü enthält das Flugbuch und öffnet den Audio-Dialog
* das Analysis-Event nimmt einen Seitennamen; die Taste K blättert
  rückwärts durch die InfoBox-Layouts; mit -touchscreen bleibt der
  Mauszeiger auf Desktops sichtbar
* Android: ein Mausrad oder ein Drehgeber scrollt und zoomt und
  stellt die Lautstärkebalken

## Flugbuch

* jeder Flug im Info-Menü und in `logbook.csv` im Datenverzeichnis:
  Start und Landung, Startart und Ausklinken, Besatzung, Flugzeug,
  Logger, freie und DMSt-Strecke mit Geschwindigkeit und Punkten,
  maximale Höhe und die Logdateien; gebildet aus den aufgezeichneten
  IGC-Dateien und NMEA-Logs, wobei die Dateien von Recorder 1 und 2
  Vorrang haben, exportierbar auf einen USB-Stick; IGC-Dateien landen
  im Ordner "igc"

## Flugsitzung

* die Sitzungsdatei wird als gegliedertes JSON gespeichert und hält
  den Start mit Pilot und Flugzeug fest, so dass ein Neustart in der
  Luft den echten Start behält und die Wiederherstellungsfrage ihn
  nennt; ein wiederhergestellter Flug endet, sobald das Flugzeug
  sicher am Boden ist
* ein nach einem Neustart fortgesetzter Flug behält seinen Start
  (Flugzeit, Starthöhe), und der Logger setzt seine IGC-Datei mit
  einem L-Record am Neustart fort, statt eine zweite Datei zu beginnen

## Vario-Seite

* ein großes rundes Vario als eigene Seite, nach dem Display des
  Larus-Frontend-Projekts, mit Ansichten je Flugzustand, einstellbar
  hinter einem Zahnrad auf der Seite selbst; sie nimmt bevorzugt den
  Live-Wind eines Sensors wie Larus oder Anemoi `[upstream PR geplant]`

## Horizont

* die Skalen des Vollbild-Horizonts zeigen das Heading mit N, O, S und
  W und die angezeigte Fahrt, wie bei einem Fluglageanzeiger; ein
  Zahnrad wählt, was die Skalen zeigen.  Das Heading sagt, woher es
  kommt - HDG von einem Kompass, HDG* für den um den Wind korrigierten
  Kurs über Grund, TRK* für den Kurs über Grund allein - auf dem
  Horizont und in der InfoBox Heading `[upstream PR]`

## Audio

* eine Einstellung "Audio-Vario" wählt Aus, Programm oder OpenVario
  (variod); der eigene Ton des Programms ist die Vorgabe, auch auf dem
  OpenVario, und nie spielen beide zugleich
* die Vario-Lautstärke geht in Schritten von 3 dB; Android hat eine
  Gesamtlautstärke unter Setup > Audio
* ein Audio-Dialog mit Gesamt- und Vario-Lautstärke als einfache
  Balken bis 100 Prozent, sofort hörbar, jeweils mit Stumm-Taste; er
  öffnet sich aus dem Schnellmenü und mit einem Tipp auf eine
  Lautstärke unter Setup > Audio

## Wiedergabe

* der Wiedergabe-Dialog ist ein Kassettendeck auf XCSoars
  Sprung-Engine: |< Anfang, T/O Start, << 10 Minuten zurück und >> 10
  Minuten vor, Wiedergabe/Pause, >| der Rest auf einmal, darunter die
  Sprünge zur nächsten Thermik, zum nächsten Gleitflug und zu einer
  Flugminute; jeder Sprung schickt die Positionen auf dem Weg durch die
  Rechner, so dass Spur, Statistik, Wind und Flugphasen vollständig
  bleiben
* "Schnelle Sprünge" (Vorgabe an) sucht den Wettbewerb während eines
  Sprungs nur einmal pro Flugminute
* LRSX-Sensorlogs werden direkt abgespielt, die Winde werden aus den
  Rohdaten geschätzt
* NMEA-Logzeilen tragen die Zeit, den Slot-Buchstaben und den Treiber
  ihres Geräts; ein NMEA-Log wird Gerät für Gerät wiedergegeben, und
  "Datenquellen" in den Wiedergabe-Optionen schaltet Geräte ab oder
  verschiebt sie, während die Wiedergabe läuft
* "NMEA-Ausgabe" in den Wiedergabe-Optionen schickt den
  wiedergegebenen Flug an die Ports mit dem Treiber "NMEA Out" - ein
  NMEA-Log Zeile für Zeile, eine IGC-Datei als Position und
  barometrische Höhe, ein Larus-Sensorlog als die Sätze eines Larus -
  mit einer Wiedergabe-Markierung; solange werden die Live-Daten nicht
  an diese Ports weitergegeben

## InfoBoxen

* OpenSoars eigene InfoBoxen, nummeriert ab 500, damit XCSoar-Updates
  sie nie verschieben, mit eigenen Gruppen in der Auswahl

## Geräte

* ein eingetragenes, aber nicht angeschlossenes Gerät wird einmal pro
  Minute neu versucht und einmal pro Stunde protokolliert
* ein eingesteckter serieller Port wird sofort geöffnet, ein
  abgezogener sofort geschlossen (Linux, OpenVario, Kobo, Windows,
  Android-USB); ein im Betrieb eingesteckter SteFly RemoteStick oder
  RotaryPanel wird auf demselben Weg gefunden
* die System-Seite zeigt die benutzten Geräte (ohne RemoteStick und
  RotaryPanel auf ihren eigenen Slots) und öffnet die Geräteliste
* Display-Auflösungen für 5,7"- und 7"-Geräte wie das SteFlyNav und
  eine Display-Auflösung für das Gerät selbst in den
  Systemeinstellungen
* eine Larus-Sensorbox lässt sich in der Geräteliste verwalten: der
  Dialog zeigt die Firmware-Version, die die Box gemeldet hat ($PLARF)
* die SteFly-Geräte werden beim Öffnen ihres Manage-Dialogs nach Info,
  Einstellungen und Tastenbelegung gefragt; die Geräteliste sucht bei
  jedem Öffnen nach neuen SteFly-Geräten
* ein SteFly-Gerät mit Firmware 4.5.0 erfährt, an welchem System es
  hängt, damit seine Systemtasten dessen Tastenkombinationen senden; wo
  es keine gibt, öffnet POWER-MENU den Ein/Aus-Dialog, und die
  Eingabedateien können die NMEA-Ereignisse STEFLY_APP_SWITCH,
  STEFLY_APP_HIDE und STEFLY_POWER_MENU belegen
* ein SteFly-Gerät, das schon Heartbeats geschickt hat und dann 20 s
  still bleibt, bekommt seinen Port neu geöffnet; der Manage-Dialog
  zeigt die USB-Diagnose der Firmware 4.5.0
* Android: ein USB-Serial-Port, dessen Leseanforderungen scheitern,
  etwa nach einem USB-Reset hinter einem Hub, wird sofort neu geöffnet,
  für jedes USB-Gerät (UsbSerial aus dem OpenSoaring-Fork)
* der Port-Monitor hat eine Schaltfläche "Senden", die einen
  eingetippten NMEA-Satz an das Gerät schreibt
* serielle Ports unter Windows werden mit dem beschriftet, was
  dahinter steckt, heißen "COMn" und werden über ihren Gerätepfad
  geöffnet, so dass auch Ports ab COM10 funktionieren
* die Systemuhr wird auch bei eingeschalteter Zeitsynchronisierung
  vom GPS gestellt und ebenso in die Echtzeituhr geschrieben

## Dialoge

* Fortschrittsbalken zeigen ihren Text und die Prozentzahl im Balken
* die Profile erscheinen mit ihrem Namen ohne ".prf", der Cursor steht
  auf dem verwendeten Profil
* schreibgeschützte Felder öffnen ihren vollen Inhalt nur dort, wo
  das Feld ihn abschneidet; eine neue Sprache, die
  Display-Ausrichtung, die Helligkeit und der Schalter Testversionen
  wirken sofort

## Repository und Downloads

* die Download-Listen bieten auch das OpenSoar-Repository, die
  OpenVario-Images und die Pakete des aktuellen OpenSoar-Release an
  (mit System > System > Testversionen auch die Testversionen); jede
  Datei zeigt Datum und Einzelheiten in einer zweiten Zeile
* Repository-Einträge werden vor und nach dem Download geprüft: ein
  Name ohne zum Typ passende Endung wird mit einer Meldung abgelehnt,
  und eine heruntergeladene Datei, deren Inhalt nicht zum Typ passt
  (eine "404"-Webseite, eine leere Datei, das falsche Format), ergibt
  eine klare Fehlermeldung
* die RASP-Datei wird nur noch auf der RASP-Seite der
  Wettereinstellungen gewählt, nicht mehr unter Standortdateien

## Frequenzkarte

* eine kleine Frequenzlisten-Datei pro Wettbewerb (`*.xcf`, gewählt
  unter System > Standortdateien > Funkfrequenzen), ein Fingertipp
  zur Standby- oder Aktiv-Frequenz; einfacher Text
  ("Name : Frequenz") oder JSON; erreichbar über Info-Seite 4/4, das
  RemoteStick-Menü und das Eingabe-Event `FrequencyCard`

## Korrekturen vor Upstream

* dieselbe Statusmeldung, die viele Male hintereinander kommt, wird
  einmal angezeigt
* Wetterüberlagerungen: libtiff wird mit zlib gebaut, so dass die
  komprimierten Vorhersagebilder gelesen werden können
* Blockbilder in formatiertem Text behalten ihre physische Größe auf
  Displays mit hoher Pixeldichte
* der Konfigurationsdialog stürzt bei einem späteren Download nicht
  mehr ab, das Kobo-Menü startet das Programm unter seinem eigenen
  Namen, und der Linux-Build findet seine Übersetzungen

## Schon in XCSoar

Diese OpenSoar-Änderungen wurden in XCSoar übernommen und haben die
Liste verlassen: der Exit-Code beim Beenden während des Starts und die
Migration vor dem Laden des Profils (in XCSoar 7.45.3) sowie in
XCSoar 7.46 der Port-Monitor-Fix für leere Grids, der durch gcc 15
kaputte Winkelvergleich, die Sicherung, die gerade benutzte Dateien
auslässt, der wiederholte serielle Schreibversuch unter Windows, der
Filter der Download-Auswahl nach Land und Text und die SDL-Timer, die
bei ständig eintreffenden Ereignissen stehen blieben.  Die
Eingabe-Events InfoBoxGeometry, DarkMode und TextSize stammen
ebenfalls aus XCSoar 7.46.  XCSoar 7.47 hat übernommen: den
Momentanwind eines externen Sensors als zweiten Pfeil auf der Karte,
das Luftraum-Warnband am unteren Rand und seine Tasten, die
Sonderzeichen der Bildschirmtastatur, das Tastaturlayout von libinput
und xkb auf der Konsole, die ein Pixel breiten Luftraum-Umrisse als
geschlossene Linien unter Android und die Einstellungen, die beim
Schließen der Konfiguration ohne Neustart wirken.  Der frühere CUPX-Workaround wurde
hinfällig, als upstream das Grundproblem zentral behob.

## Build- und Release-Infrastruktur

* nativer Windows-Build mit CMake und Visual Studio (2022/2026), nur
  noch OpenGL-Rendering; alle Fremdbibliotheken werden beim ersten
  Build automatisch mitgebaut; jeder Branch baut in einem eigenen
  Ordner mit eigener Solution, und ein Build im Ordner eines anderen
  Branches bricht ab, bevor etwas übersetzt wird
* OpenGL überall, auch im make-Build (TARGET=WIN64 ist der
  OpenGL/ANGLE-Build)
* make: Marken-Ziele und Paketnamen aus `OpenSoar.config`,
  OpenVario-Ziele OPENVARIO und CUBIE2; `MakeAll.sh` baut alle
  veröffentlichten Ziele und sammelt die Pakete (Windows-Zip mit den
  ANGLE-DLLs, Debian-Paket, KoboRoot.tgz)
* das Log heißt OpenSoar.log, die Logs der letzten neun Läufe bleiben
  erhalten; langsame Kartenbilder werden mit dem Teil protokolliert,
  der die Zeit brauchte
* GitHub-CI baut und veröffentlicht das Windows-Paket für jedes
  Release-Tag; `.tN`-Tags werden Pre-Releases mit der Testing-Variante
* Versionsschema: `MAJOR.MINOR` folgen der XCSoar-Basisversion, die
  dritte Zahl ist der OpenSoar-Release-Zähler, `.tN` bezeichnet die
  N-te Testversion, eine numerische vierte Stelle ein Bugfix-Release
