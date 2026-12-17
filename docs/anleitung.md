# LED-Lampe: Anleitung

[English version](user-guide.md)

Ihre LED-Lampe ist vor allem eine stimmungsvolle Weihnachtsbeleuchtung: Auf
Tastendruck leuchtet sie in sieben Lichtmodi, ganz ohne Einrichtung.
Wie das geht, steht in **Teil 1**.

Möchten Sie die LED-Lampe zusätzlich mit Handy oder Laptop steuern (Farben
wählen, Lichtmodi im Browser umschalten), verbinden Sie sie einmal mit Ihrem
WLAN zu Hause. Das erklärt **Teil 2** Schritt für Schritt. Technisches
Vorwissen brauchen Sie für beides nicht.

## Ihre Angaben

| Angabe | Wert |
|:-------|------|
| **Anzahl LEDs** (Wert hängt von der verwendeten Hardware ab) | ________ |
| **Hostname** (wählen Sie in Schritt 5; ohne Änderung: `led-signal-basis`) | ________ |

In dieser Anleitung steht **`<Hostname>`** für den Hostnamen, den Sie hier
eingetragen haben.

## Teil 1: Lichtmodi per Taster

### Einschalten und Lichtmodus starten

1. Stecken Sie das USB-Kabel in die LED-Lampe und in ein USB-Netzteil
   (z. B. ein Handy-Ladegerät).
2. Die LED-Lampe startet im normalen Betrieb. Ist sie noch nicht in Ihrem WLAN
   eingerichtet, blinkt sie weiß und farbig (das ist ihr WLAN-Passwort, siehe
   Teil 2), sonst funkelt sie bunt.
3. Drücken Sie **einmal kurz** den Taster. Die LED-Lampe startet neu und
   leuchtet nach etwa einer Sekunde im ersten Lichtmodus: **Kerzenschein**.

### Lichtmodus wechseln

Jeder weitere kurze Druck auf den Taster schaltet zum nächsten Lichtmodus.
Nach dem siebten kommt wieder der erste.

| Nr. | Lichtmodus | So sieht es aus |
|:----|:-----------|:----------------|
| 1 | Kerzenschein | Warmweiß; jeder LED-Strang flackert für sich, und ab und zu wird einer kurz dunkler, wie eine Kerze im Luftzug |
| 2 | Goldene Sterne | Gedämpftes Warmweiß; ab und zu blitzt eine einzelne LED golden oder weiß auf und klingt langsam aus |
| 3 | Bunte Lichterkette | Jeder LED-Strang in Rot, Grün, Gold oder Blau; die Stränge werden nacheinander heller und dunkler, und die Farben wandern um den Baum |
| 4 | Rot-Gold-Grün | Der ganze Baum wechselt sehr langsam die Farbe; der Wechsel wandert von unten nach oben |
| 5 | Schneefall | Schwaches, kühles Weißblau; in jedem LED-Strang fällt ab und zu eine weiße Flocke von oben nach unten |
| 6 | Kaminglut | Rot und Orange glimmen unregelmäßig, unten am hellsten; ab und zu lodert ein Strang auf |
| 7 | Silvesterrakete | Eine gelb-orange Rakete steigt zügig in einem LED-Strang auf, oben leuchtet es rundherum in einer zufälligen Farbe auf, dann fällt die Farbe langsam nach unten und wird dunkler; nach einer kurzen Pause startet die nächste |

Bis auf die Silvesterrakete wechseln alle Lichtmodi langsam und sanft; nichts blinkt hektisch.

### Ausschalten und zurück zum normalen Betrieb

Halten Sie den Taster **3 Sekunden** gedrückt, bis die LEDs ausgehen: Die
LED-Lampe ist aus, auch wenn das USB-Kabel steckt. Ein **kurzer** Druck schaltet
sie wieder ein. Sie merkt sich den Lichtmodus nicht: Danach (wie nach Ab- und
Wiedereinstecken des USB-Kabels) ist sie im normalen Betrieb, und der nächste
Tastendruck beginnt wieder mit Kerzenschein.

### Gut zu wissen

- Solange ein Lichtmodus per Taster läuft, sind WLAN und Bluetooth der
  LED-Lampe aus. Ihre Seite im Browser ist dann nicht erreichbar.
- Die Lichtmodi sind dafür gemacht, dass die LEDs in senkrechten Strängen am
  Baum hängen, abwechselnd von unten nach oben und von oben nach unten. Hängen
  sie anders, fällt zum Beispiel der Schnee nicht nach unten.

### Lichtmodi im Browser

Ist die LED-Lampe in Ihrem WLAN eingerichtet (Teil 2), können Sie die
Lichtmodi auch im Browser wählen. WLAN und Bluetooth bleiben dabei an.

1. Öffnen Sie im Browser `http://<Hostname>.local`
   (siehe „Die LED-Lampe später wiederfinden“ in Teil 2).
2. Tippen Sie oben im Menü auf **Lichtmodus**.
3. Tippen Sie auf einen Lichtmodus. Er erscheint sofort an der LED-Lampe.
   **Signal** ist der normale Betrieb: Die LED-Lampe funkelt in ihren Farben.

Wählt jemand neue Farben (im Browser oder per Bluetooth), wechselt die
LED-Lampe von selbst zurück zu **Signal**. Nach dem Aus- und Einstecken ist
ebenfalls wieder **Signal** aktiv.

## Teil 2: Einrichtung im WLAN (optional)

Diesen Teil brauchen Sie nur, wenn Sie die LED-Lampe mit Handy oder Laptop
steuern möchten. Für die Lichtmodi per Taster ist er nicht nötig.

### Was Sie brauchen

- die LED-Lampe mit USB-Kabel und einem USB-Netzteil (z. B. ein Handy-Ladegerät)
- ein Smartphone, Tablet oder einen Laptop mit WLAN
- den **Namen** Ihres WLANs zu Hause und das **WLAN-Passwort**
  (steht oft auf der Rückseite Ihres Routers)
- etwas zum Schreiben (Zettel und Stift)

> **Wichtig:** Die LED-Lampe funktioniert nur mit einem **2,4-GHz-WLAN**. Die meisten
> Router bieten das an. Wenn Ihr Router zwei Netze anbietet (z. B. „MeinWLAN“
> und „MeinWLAN-5G“), nehmen Sie das **ohne** „5G“.

### Überblick

1. LED-Lampe einschalten: Sie öffnet ein eigenes kleines WLAN.
2. Das Passwort dieses WLANs von der LED-Lampe ablesen: Es wird mit Farben geblinkt (wie das genau geht, erklärt Schritt 2).
3. Mit Handy oder Laptop in das WLAN der LED-Lampe gehen.
4. Im Browser die Anzahl der LEDs einstellen.
5. Im Browser Ihr WLAN zu Hause eintragen und einen Namen für die LED-Lampe wählen.
6. Fertig: Die LED-Lampe verbindet sich mit Ihrem WLAN und funkelt.

### Schritt 1: LED-Lampe einschalten

Stecken Sie das USB-Kabel in die LED-Lampe und in das Netzteil.

Beim allerersten Einschalten kennt die LED-Lampe Ihr WLAN noch nicht. Sie öffnet
deshalb **ihr eigenes WLAN**, damit Sie sie einrichten können. Das erkennen
Sie daran, dass alle LEDs **gemeinsam weiß und farbig blinken**: Die LED-Lampe zeigt
Ihnen ihr Passwort.

### Schritt 2: Das Passwort von der LED-Lampe ablesen

Das Passwort besteht aus **16 Buchstaben**, und jeder Buchstabe ist entweder
**r**, **g** oder **b**:

| Farbe an der LED-Lampe | Buchstabe |
|:--------------|-----------|
| 🔴 Rot        | **r**     |
| 🟢 Grün       | **g**     |
| 🔵 Blau       | **b**     |

Weil 16 Buchstaben am Stück schwer zu merken sind, zeigt die LED-Lampe sie in
**4 Gruppen zu je 4 Buchstaben**. Jede Gruppe läuft so ab:

1. **Kurzes weißes Blinken** sagt Ihnen, welche Gruppe jetzt kommt:
   1 × weiß = Gruppe 1, 2 × weiß = Gruppe 2, 3 × weiß = Gruppe 3, 4 × weiß = Gruppe 4.
2. Nach einer kurzen Pause leuchten **4 Farben** nacheinander, jede etwa
   1 Sekunde lang, mit einer kurzen dunklen Pause dazwischen. Das sind die
   4 Buchstaben dieser Gruppe.
3. Eine etwas längere Pause, dann kommt die nächste Gruppe.

Nach Gruppe 4 fängt alles wieder bei Gruppe 1 an. Ein ganzer Durchlauf dauert
etwa 40 Sekunden.

**Tipp:** Zeichnen Sie sich vorher diese Tabelle auf und tragen Sie die
Buchstaben ein. Wenn Sie eine Gruppe verpassen, warten Sie einfach, bis sie
wieder an der Reihe ist.

| Gruppe 1 | Gruppe 2 | Gruppe 3 | Gruppe 4 |
|----------|----------|----------|----------|
| _ _ _ _  | _ _ _ _  | _ _ _ _  | _ _ _ _  |

**Beispiel:** Sie sehen 1 × weiß, dann Rot, Rot, Blau, Grün. Gruppe 1 ist also
`rrbg`. Das ganze Passwort sieht dann z. B. so aus: `rrbggbrbbgrrgbbr`.

Schreiben Sie das Passwort **klein** und **ohne Leerzeichen** auf.

> Das Passwort bleibt immer gleich, auch nach dem Aus- und Einschalten. Heben
> Sie den Zettel also gut auf.

### Schritt 3: Mit dem WLAN der LED-Lampe verbinden

1. Öffnen Sie auf Ihrem Handy oder Laptop die **WLAN-Einstellungen**
   (dort, wo Sie sonst auch ein WLAN auswählen).
2. Suchen Sie in der Liste ein WLAN, das mit **`led_signal_basis-`** beginnt,
   gefolgt von vier Zeichen, z. B. `led_signal_basis-3F7A`.
3. Tippen Sie darauf und geben Sie das Passwort aus Schritt 2 ein.

Sobald Sie verbunden sind, **hört die LED-Lampe auf, das Passwort zu blinken**, und
beginnt bunt zu funkeln. So wissen Sie: Die Verbindung hat geklappt.

**Hinweise für Handys:**

- Viele Handys melden jetzt „**Kein Internetzugang**“ oder fragen, ob Sie
  verbunden bleiben möchten. Das ist normal, denn die LED-Lampe hat kein Internet.
  Wählen Sie **„Verbunden bleiben“** bzw. **„Ja“**.
- Falls die Seite im nächsten Schritt nicht lädt, schalten Sie die **mobilen
  Daten** kurz aus. Manche Handys versuchen sonst, die Seite über das
  Mobilfunknetz zu öffnen.

### Schritt 4: Anzahl der LEDs einstellen

Die LED-Lampe muss wissen, wie viele LEDs sie hat. Ab Werk ist sie auf **16**
eingestellt. Steht unter [Ihre Angaben](#ihre-angaben) eine andere Zahl, stellen
Sie sie hier ein, sonst bleiben einzelne LEDs dunkel. Steht dort 16, können Sie
diesen Schritt überspringen.

1. Öffnen Sie den **Browser** (z. B. Safari, Chrome, Firefox oder Edge).
2. Tippen Sie oben in die Adresszeile genau dies ein und bestätigen Sie:

   **`http://192.168.4.1`**

3. Es erscheint die Seite **LED-Signal**. Ist die Seite auf Englisch, tippen
   Sie oben rechts auf **DE**.
4. Tippen Sie oben im Menü auf **Einstellungen** und dann in der zweiten
   Menüzeile auf **LED-Strip**.
5. Tragen Sie bei **Anzahl LEDs** die Zahl aus „Ihre Angaben“ ein.
6. **Datenleitung (GPIO) nicht ändern!** Ein falscher Wert hier lässt die
   LED-Lampe ganz dunkel bleiben.
7. Tippen Sie auf **Speichern und neu starten**.

Die LED-Lampe startet neu und blinkt danach wieder ihr Passwort. Ihr Handy
verbindet sich meist von selbst wieder mit dem WLAN der LED-Lampe; falls nicht,
wählen Sie es wie in Schritt 3 erneut aus.

### Schritt 5: Ihr WLAN zu Hause eintragen

1. Öffnen Sie im Browser **`http://192.168.4.1`** (wie in Schritt 4). Es
   erscheinen die WLAN-Einstellungen. (Sind Sie auf einer anderen Seite, tippen Sie oben auf
   **Einstellungen** und dann auf **WLAN**.)
2. Füllen Sie das Formular aus:

   | Feld | Was Sie eintragen |
   |------|-------------------|
   | **WLAN (SSID)** | Den Namen Ihres WLANs zu Hause, genau so geschrieben wie auf dem Router (auf Groß- und Kleinschreibung achten) |
   | **WLAN-Passwort** | Das Passwort Ihres WLANs zu Hause |
   | **offenes WLAN (kein Passwort)** | Nur ankreuzen, wenn Ihr WLAN wirklich kein Passwort hat. Sonst frei lassen. |
   | **Hostname** | Der Name, unter dem Sie die LED-Lampe später finden. Sie können `led-signal-basis` stehen lassen oder einen eigenen Namen wählen (siehe unten). |

**Den Hostnamen wählen:** Der Hostname ist der Name der LED-Lampe in Ihrem
WLAN. Unter diesem Namen rufen Sie sie später im Browser auf. Haben Sie mehrere
LED-Lampen, braucht jede einen eigenen Namen. Für den Namen gilt:

- 1 bis 32 Zeichen
- nur Kleinbuchstaben `a`–`z` (keine Umlaute, kein `ß`), Ziffern `0`–`9` und
  der Bindestrich `-`
- keine Leerzeichen, kein Bindestrich am Anfang oder Ende

Beispiele: `wohnzimmer`, `lampe-kueche`, `led-2`. Tragen Sie den Namen unter
[Ihre Angaben](#ihre-angaben) ein.

3. Tippen Sie auf **Speichern und neu starten**.

Die Seite meldet „Gespeichert. Das Gerät startet neu …“. Die LED-Lampe startet
jetzt neu. Das WLAN der LED-Lampe verschwindet dabei, und Ihr Handy wechselt von
selbst zurück in Ihr WLAN zu Hause (oder Sie wählen es wieder aus).

### Schritt 6: Geschafft?

Beobachten Sie die LED-Lampe etwa 20 Sekunden lang:

| Was die LED-Lampe zeigt | Was das bedeutet |
|--------------------|------------------|
| Alle LEDs leuchten kurz **grün**, danach **funkelt** die LED-Lampe bunt | ✅ Geschafft! Die LED-Lampe ist mit Ihrem WLAN verbunden. |
| Die LED-Lampe blinkt wieder **weiß und farbig** (das Passwort) | ❌ Die Verbindung hat nicht geklappt. Siehe „Wenn etwas nicht klappt“. |

Ab jetzt verbindet sich die LED-Lampe bei jedem Einschalten von selbst mit Ihrem WLAN.

### Die LED-Lampe später wiederfinden

Wenn Handy oder Laptop im selben WLAN sind wie die LED-Lampe, öffnen Sie im Browser:

**`http://<Hostname>.local`**

Setzen Sie für `<Hostname>` den Namen aus [Ihre Angaben](#ihre-angaben) ein.
Beispiel: Hostname `wohnzimmer` → `http://wohnzimmer.local`. Haben Sie den
Hostnamen nicht geändert, lautet die Adresse `http://led-signal-basis.local`.

Dort können Sie zum Beispiel die Farben der LED-Lampe einstellen oder unter
**Lichtmodus** einen Lichtmodus wählen (siehe Teil 1). Unter
**Einstellungen** → **WLAN** können Sie auch den Hostnamen später noch ändern,
unter **Einstellungen** → **LED-Strip** die Anzahl der LEDs.

Falls die Adresse nicht funktioniert (das kommt bei manchen Android-Handys vor):
Schauen Sie in der Geräteliste Ihres Routers nach einem Gerät namens
**`<Hostname>`**. Dort steht ihre Adresse, etwa `192.168.178.42`. Tippen
Sie diese mit `http://` davor in den Browser ein.

## Wenn etwas nicht klappt

**Die LED-Lampe blinkt nach dem Speichern wieder das Passwort.**
Sie konnte sich nicht mit Ihrem WLAN verbinden und hat wieder ihr eigenes WLAN
geöffnet. Prüfen Sie:

- Ist der WLAN-Name genau richtig geschrieben (Groß-/Kleinschreibung,
  Leerzeichen, Bindestriche)?
- Ist das WLAN-Passwort richtig? Es muss 8 bis 63 Zeichen lang sein.
- Ist es ein **2,4-GHz-WLAN** (nicht das „5G“-Netz)?
- Steht die LED-Lampe nah genug am Router?

Verbinden Sie sich dann wie in **Schritt 3** wieder mit der LED-Lampe und
tragen Sie Ihr WLAN wie in **Schritt 5** noch einmal ein. Die Seite zeigt Ihr
gespeichertes WLAN schon an; ein leeres Passwort-Feld bedeutet „Passwort nicht
ändern“, tragen Sie es also im Zweifel noch einmal ein.

**Die Seite meldet „Hostname: 1 bis 32 Zeichen …“.**
Der Hostname enthält ein Zeichen, das nicht erlaubt ist (z. B. ein Leerzeichen
oder einen Umlaut). Siehe „Den Hostnamen wählen“ in Schritt 5.

**Einzelne LEDs bleiben dunkel.**
Die eingestellte Anzahl LEDs ist zu klein. Stellen Sie die richtige Zahl wie in
Schritt 4 ein; ist die LED-Lampe schon im WLAN, unter
`http://<Hostname>.local` → **Einstellungen** → **LED-Strip**.

**Ich finde das WLAN `led_signal_basis-…` nicht.**

- Blinkt die LED-Lampe weiß und farbig? Wenn nicht, ist sie vielleicht schon mit
  einem WLAN verbunden (sie funkelt dann einfach).
- Warten Sie nach dem Einschalten etwa 20 Sekunden und aktualisieren Sie die
  WLAN-Liste.
- Ziehen Sie das USB-Kabel kurz ab und stecken Sie es wieder ein.

**Die Seite `http://192.168.4.1` lädt nicht.**

- Sind Sie noch mit dem WLAN `led_signal_basis-…` verbunden? Manche Handys
  wechseln still und leise zurück ins WLAN zu Hause.
- Mobile Daten ausschalten und erneut versuchen.
- Genau `http://192.168.4.1` eintippen, nicht in die Suchmaschine.

**Das Passwort wird nicht angenommen.**

- Nur die Buchstaben `r`, `g` und `b`, alles **klein**, ohne Leerzeichen,
  genau 16 Buchstaben.
- Lesen Sie es im Zweifel noch einmal ab: Trennen Sie dazu Ihr Gerät vom WLAN
  der LED-Lampe, dann beginnt sie wieder mit dem Blinken.

**Mein WLAN zu Hause hat sich geändert (neuer Router, neues Passwort).**
Nichts zu tun: Findet die LED-Lampe Ihr WLAN nicht mehr, startet sie nach etwa
2 Minuten neu und öffnet wieder ihr eigenes WLAN. Dann richten Sie sie ab
**Schritt 2** neu ein; Schritt 4 können Sie dabei überspringen.

**Der Taster reagiert nicht.**
Drücken Sie kurz, aber deutlich. Hilft das nicht, ziehen Sie das USB-Kabel kurz
ab und stecken es wieder ein, und versuchen Sie es noch einmal.

**Die LED-Lampe leuchtet plötzlich im Lichtmodus und ihre Seite im Browser ist
nicht erreichbar.**
Jemand hat den Taster gedrückt; im Lichtmodus per Taster sind WLAN und
Bluetooth aus. Ziehen Sie das USB-Kabel kurz ab und stecken Sie es wieder ein.

**Gut zu wissen:** Jeder, der im selben WLAN ist, kann die Seite der LED-Lampe
öffnen und die Einstellungen ändern. Es gibt keine Anmeldung.

## Neue Versionen

Die neueste Fassung dieser Anleitung und neue Versionen der Software für die
LED-Lampe finden Sie hier:

**<https://github.com/Theannor/led_signal_basis/releases>**

Welche Version Ihre LED-Lampe hat, sehen Sie auf ihrer Seite unter **Status**
(Zeile **Version**). Das Aufspielen einer neuen Software braucht einen Computer
mit USB-Kabel und etwas technisches Geschick. Wie das geht, steht (auf
Englisch) hier:

**<https://github.com/Theannor/led_signal_basis#install-a-release-on-the-esp32>**

Im Zweifel fragen Sie die Person, von der Sie die
LED-Lampe bekommen haben.
