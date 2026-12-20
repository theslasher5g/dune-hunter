# Dune Hunter

Eigenständiges Third-Person-Sci-Fi-Western-Spiel mit Unreal Engine 5, C++ und Blueprints.
Phase 1: eine begehbare Wüstensiedlung mit Cantina, Zivilisten, Patrouillen,
Blaster-Kampf und einem Bounty Board. Alle Figuren, Rüstungen, Namen und Logos
werden eigenständig gestaltet.

## Spieler und Blaster im Editor starten

Das Projekt verwendet [UE 5.9](https://www.unrealengine.com/news/unreal-engine-5-9-is-now-available)
und das [Third-Person-Template](https://dev.epicgames.com/documentation/en-us/unreal-engine/third-person-template-in-unreal-engine)
für Mesh und Animation. Das Setup liest beides aus den Vorgaben von
`BP_ThirdPersonCharacter`, sodass andere Animationsnamen im Template unterstützt werden.
Die C++-Klasse `ADHPlayerCharacter` implementiert die Steuerung.
Das Setup erzeugt fünf Blueprints, Materialien und Datentabellen sowie zwei Karten
mit World Partition. In `L_PlayerTest` lassen sich Bewegung und Waffen isoliert prüfen.
In `L_TatooTestmap` stehen die Siedlung, acht Zivilisten, fünf Wachen und das Bounty Board.

### Voraussetzungen

- UE 5.9 mit **Templates and Feature Packs**. Der Patchstand wird beim Setup aus
  `Engine/Build/Build.version` ausgegeben. Ein bestimmter Patch ist noch nicht getestet.
- Unter Windows Visual Studio 2026 oder VS 2022 ab 17.14 mit **Game development with C++**
  und passendem Windows SDK. Unter Linux die für diese UE-Version vorgesehene Toolchain.
  Siehe [Epic Release Notes](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-engine-5-9-release-notes).
- Git, Git LFS und Python 3.9+ für den Aufruf außerhalb des Editors.
- Unter Windows außerdem **.NET Framework 4.8 SDK** und **.NET Framework 4.8 Targeting Pack**
  über den Visual Studio Installer unter **Einzelne Komponenten** installieren.
  Das SwarmInterface-Modul des Editors benötigt das Framework SDK zusätzlich zur Runtime.

### Erststart unter Windows

Bei einem frischen Checkout diese Befehle in PowerShell ausführen. Bei einem vorhandenen
Checkout im Projektordner mit `git switch main` und `git pull --ff-only origin main`
aktualisieren, danach ab `git lfs pull` fortfahren.

```powershell
git lfs install
git clone https://github.com/theslasher5g/dune-hunter.git
Set-Location dune-hunter
git lfs pull
py -3 Tools/setup_player.py "C:\Program Files\Epic Games\UE_5.9"
```

Die letzte Zeile bei geschlossenem Editor mit dem eigenen Installationspfad ausführen.
Unter Linux lautet der Aufruf beispielsweise `python3 Tools/setup_player.py /opt/UE_5.9`.
Das Skript baut `DuneHunterEditor` in Development, kopiert lokal die Charakterinhalte
und führt das Unreal-Python-Skript in einem eigenen Editorprozess aus. Erst nach der
Erfolgsmeldung `DuneHunter.uproject` öffnen und in `L_PlayerTest` auf **Play** klicken.

**Wenn das Template nur als Paket installiert ist**, im Unreal Project Browser ein
separates Projekt über **Games → Third Person → C++ → Variant None** erstellen,
den Editor schließen und den Ordner mit dessen `.uproject` angeben.

```powershell
py -3 Tools/setup_player.py "C:\Program Files\Epic Games\UE_5.9" --template "D:\UE\ThirdPersonSource"
```

Das Setup lässt bestehende Blueprints und Level bestehen. Bei abweichenden lokalen
Template-Dateien bricht es vor dem Kopieren ab. Details zu einem fehlgeschlagenen
Editorlauf stehen in `Saved/Logs/DuneHunter.log`. Eine unvollständige Map zuerst im
Editor prüfen und sichern. Das Setup ersetzt sie nicht automatisch.

### Build-Abbruch beim SwarmInterface-Modul

Die Meldung `Could not find NetFxSDK install dir` bedeutet, dass Unreal das
.NET Framework SDK nicht findet. Dieser Abbruch erfolgt vor der C++-Kompilierung.
Ein erfolgreicher Projekt-Build ist damit noch nicht geprüft.

1. Unreal Editor und Visual Studio schließen.
2. Im **Visual Studio Installer** bei der verwendeten Installation **Ändern** öffnen.
3. Unter **Einzelne Komponenten** das **.NET Framework 4.8 SDK** und das
   **.NET Framework 4.8 Targeting Pack** auswählen und installieren.
4. Eine neue PowerShell im Projektordner öffnen und den Build erneut starten.

```powershell
& "C:\Program Files\Epic Games\UE_5.9\Engine\Build\BatchFiles\Build.bat" DuneHunterEditor Win64 Development "-Project=$PWD\DuneHunter.uproject" -WaitMutex
```

Der Pfad muss zur eigenen UE-Installation passen. Die Framework-Runtime allein
enthält die benötigten SDK-Dateien nicht. Auch das moderne .NET SDK ersetzt diese
Framework-Komponenten nicht. Bei einem weiteren Abbruch steht die erste konkrete
Fehlermeldung in `%LOCALAPPDATA%\UnrealBuildTool\Log.txt`.

### Steuerung

| Aktion | Tastatur und Maus | Gamepad |
| --- | --- | --- |
| Bewegen | W, A, S, D | Linker Stick |
| Umschauen | Maus | Rechter Stick |
| Sprinten | Linke Umschalttaste halten | Linken Stick gedrückt halten |
| Ducken | Linke Strg-Taste halten | B / Kreis halten |
| Schulterzielen | Rechte Maustaste halten | LT / L2 halten |
| Springen | Leertaste | A / Kreuz |
| Blaster | Linke Maustaste halten | RT / R2 halten |
| Board öffnen, weiter, schließen | E | X / Quadrat |

### Schritt 3 prüfen

Das Setup auch bei vorhandener Testmap erneut ausführen. In `L_PlayerTest` steht links
vor dem Start eine Kugel. Sie zieht bei jedem nicht tödlichen Treffer 35 Lebenspunkte ab.
Mit drei einzelnen Schüssen fällt die Spielerleiste von 100 auf 65, 30 und 0. Nach zwei
Sekunden startet die Figur wieder mit voller Gesundheit. Ein vierter Treffer zerstört
das Ziel. Play neu starten, um das Ziel zurückzusetzen. Aus der Deckung prüfen, dass
der Bolzen an einer Wand vor dem Lauf endet. Die Kamera wählt den Zielpunkt,
der Treffer wird sofort ab der Mündung berechnet. Der Bolzen ist rein visuell.

`BP_DHPlayer` enthält Health und Blaster. Schaden, Reichweite, Schussintervall und
Lebenspunkte sind in den Komponenten einstellbar. Für den Einzelspieler-Prototyp
läuft der Schaden über ApplyPointDamage und OnTakeAnyDamage. Diese Schnittstelle
und die Ereignisse OnHealthChanged und OnDeath trennen Treffer von der Lebensverwaltung.
Der Blaster verwendet eine einfache Blockform ohne Handanimation.

### Im Editor prüfen

1. In **World Settings** die World Partition prüfen. **Play** im Modus **Selected Viewport**
   mit einem lokalen Spieler starten. Die Template-Figur soll vor dem niedrigen Durchgang stehen.
2. Kamera um 90° drehen und vorwärts laufen. Die Bewegung folgt der Kamera.
   W und S zusammen heben sich auf. Diagonales Laufen erhöht die Höchstgeschwindigkeit nicht.
3. Sprint halten und dann zielen. Die Kamera wechselt weich nach rechts, die Figur folgt
   der Blickrichtung und bewegt sich langsamer. Seitwärts laufen, Zielen loslassen und
   bei weiter gehaltenem Sprint wieder beschleunigen.
4. Unter dem Durchgang ducken und dort Strg loslassen. Die Kapsel soll erst im Freien
   wieder aufstehen. Seitlich über das niedrige Hindernis springen. An der Wand die
   Kamera hinter die Figur schwenken und auf Kamerakollision achten.
5. Mit Gamepad wiederholen. Nach dem Loslassen darf der Stick keine Bewegung auslösen.
   Play beenden und neu starten. Jede Eingabe soll weiterhin nur einmal wirken.

Die Stock-Animation kann beim Ducken aufrecht bleiben. Geprüft wird hier die
Kollision der Figur. Eigene Rüstungen, Duck- und Waffenposen sind noch nicht enthalten.
Der UE-Build, die Asset-Erzeugung und diese Spieltests sind noch nicht in einer
realen UE-Installation verifiziert.

### Feintuning und Assets

In `Content/DuneHunter/Characters/BP_DHPlayer` unter **Class Defaults** lassen sich
Geschwindigkeiten, Kameraabstand, Schulterversatz, Sichtfeld, Übergangsdauer,
Sticksensitivität, Totzone und Mausempfindlichkeit ändern. `BP_DHGameMode` setzt den
Spieler als Default Pawn. Enhanced Input erzeugt die Aktionen und den Kontext pro
Spieler zur Laufzeit. Die Tastenbelegung liegt in
[DHPlayerInput.cpp](Source/DuneHunter/Characters/DHPlayerInput.cpp).

Das öffentliche Repository enthält keine Epic-Binärassets. Die Template-Ordner
`Content/Characters/`, `Content/ThirdPerson/`, `Content/Input/` und
`Content/LevelPrototyping/` werden lokal importiert und von Git ignoriert.
Eigene Figuren gehören nach `Content/DuneHunter/Characters/`. Spiel-Blueprints, Maps
und ihre zugehörigen `__ExternalActors__` und `__ExternalObjects__` zusammen halten.
Vor dem Veröffentlichen von Assets die Weitergaberechte prüfen.

## Schritt 4 im Editor prüfen

Nach dem Setup in **File → Open Level** die Karte
`/Game/DuneHunter/Maps/L_TatooTestmap` wählen und Play starten. Die Standardkarte
`L_PlayerTest` bleibt für die Blasterprüfung verfügbar.

![Lageplan der Siedlung](Docs/PLAN.svg)

1. Geradeaus zur Cantina gehen. Theke, zwei Nischen mit Tischen, Bühne und vier
   lokale Leuchten prüfen. Die sechs Häuser sind von der mittleren Straße zugänglich.
2. In World Settings die World Partition und im Outliner zwei Directional Lights
   mit Atmosphärenindizes 0 und 1 prüfen. Nur die Hauptsonne wirft Schatten.
   Die kleine Siedlung bleibt über Is Spatially Loaded = false vollständig geladen.
3. Unter DuneHunter/Materials drei Master und acht Instanzen öffnen. Die Instanzen
   verwenden Tint, Roughness und Metallic. Anzeigenamen nur in Data/DT_Names ändern.
4. Die 13 DHSettlementPoint-Actors enthalten fünf Laufwege, drei Sitze und fünf
   Patrouillen. Eine Spline im Editor auswählen, um die Punkte zu bearbeiten.

Beim nächsten Setup bleiben Karte, Materialien und Namen erhalten. Nur die Option
`--rebuild-desert` ersetzt alle mit `DH_GeneratedDesert` markierten Actors mitsamt
lokalen Änderungen. Vorher die Karte und ihre externen Actors sichern. Der Entwurf
liegt in `Tools/Scripts/desert_layout.py`. Mit `python -m unittest discover -s Tools/Scripts`
lassen sich Laufwege, Sitzflächen und Türen ohne Engine geometrisch prüfen.
Der Test ersetzt keine Kollisionsprüfung im Editor.

[Assetquellen und Lizenzen](Docs/ASSETS.md) · [Art-Briefings](Docs/ART_BRIEFS.md)

## Schritt 5 im Editor prüfen

Das Setup erneut ausführen. Auch bestehende, markierte Walk- und Seat-Punkte
erhalten die Klasse `BP_DHCivilian`, sofern sie noch die native Standardklasse verwenden.
In `L_TatooTestmap` mit **Play** starten. Die fünf Fußgänger folgen geschlossenen
Splines, zwei Gäste sitzen in den Tischnischen und einer am Tresen. Die fünf
Patrouillenpunkte erzeugen zusätzlich je eine Wache.

In Sichtweite bis auf drei Meter herangehen. Fußgänger schauen kurz zum Spieler.
Unter 1,55 Metern versuchen sie einen freien Schritt zur Seite oder zurück.
Dann Abstand nehmen und prüfen, ob sie ihren Weg fortsetzen. Hinter Wänden soll
keine Blickreaktion beginnen. Sitzende Gäste drehen nur den Oberkörper zurück
und bleiben am Platz. Zweimal neu starten und auf doppelte Spawns achten.

`BP_DHCivilian` enthält die Parameter für Geschwindigkeit, Blickdauer, Abstände,
Schrittlänge, Sitzhöhe und Mantelfarben. Der Behavior Tree mit Blackboard wird
in C++ pro Figur angelegt und priorisiert Reaktion, Sitzen und Gehen. Die
Platzhalter nutzen bewegliche Grundformen. Die Routen haben freie, gerade
Teilstücke. Bei Umbauten die Splines anpassen, da die lokale Ausweichbewegung
keine Wegsuche um neu errichtete Wände bietet.

## Schritt 6 im Editor prüfen

In `L_TatooTestmap` der gestrichelten Route auf dem Lageplan folgen. Jede
Wache trägt einen kantigen Helm mit zwei Linsen und eine ockerfarbene Schulterplatte.
Der Körper ist ein statischer Platzhalter. Im Blueprint `BP_DHTrooper` lassen sich
Lauftempo, Streuung, Schussintervall und Deckungsradien einstellen.

1. Hinter einer Wand in Hörweite schießen. Die Wache soll sich dem Geräusch
   zuwenden und suchen. Ohne Sichtkontakt darf sie nicht schießen.
2. Ins Sichtfeld treten. Nach 1,2 Sekunden ununterbrochener Sicht wechselt
   die Wache von Suspicious zu Combat. Vier Treffer mit Standardwerten besiegen
   eine Wache. Bei eigenem Tod erfolgt der Neustart am PlayerStart.
3. Nach drei Schüssen fragt die Wache EQS nach naher Deckung. Auf der flachen
   Karte gelten nur direkt erreichbare Punkte hinter statischer Geometrie.
   Gibt es keinen passenden Punkt, bleibt sie am Feuerstand. Sonst läuft sie
   in Deckung und kehrt nach einer Pause zurück.
4. Die Sicht unterbrechen. In Search schwenkt die Wache um die letzte bekannte
   Richtung. Ohne weiteren Reiz setzt sie nach fünf Sekunden die Patrouille fort.
   `BP_DHTrooperController` stellt Bestätigungs- und Suchzeit bereit.

Der Standalone-Test `Tests/GuardAlert.cpp` prüft die C++-Zustandslogik ohne UE.
Er prüft weder die Wahrnehmung der Engine noch die Ausführung des Behavior Trees.

## Schritt 7 im Editor prüfen

In der Cantina geradeaus zwischen Theke und Bühne zur beschrifteten Tafel gehen.
Auf höchstens 3,5 Meter herantreten und zur Tafel schauen. Mit **E** oder
**X / Quadrat** die Liste öffnen. Die drei Einträge zeigen Alias, Ort, Fraktion und
Belohnung. Erneutes Drücken blättert bei längeren Listen weiter und schließt die
letzte Seite. Wegdrehen oder Weggehen schließt die Liste ebenfalls.
Während die Liste offen ist, bleibt der Blaster gesperrt.

Einträge in `Content/DuneHunter/Data/DT_Bounties` ändern. Die Felder Location
und Faction verweisen auf Zeilen-IDs in `DT_Names`. Die Liste ist ein Platzhalter
ohne Auftragsannahme oder Zielverfolgung. Das Setup ergänzt in bereits erzeugten
Karten die fehlende Tafel und die Patrouillenklassen ohne `--rebuild-desert`.

### Automatischer Spieltest für die Standardwerte

Je Karte eine frische **Play-in-Editor**-Sitzung mit einem Spieler im selben
Prozess starten. Die Figur stehen lassen und im Output Log als **Python**
ausführen. Im folgenden Beispiel den Projektpfad einsetzen.

```python
exec(open(r"D:\UE\dune-hunter\Tools\Scripts\verify_play.py", encoding="utf-8").read())
```

In der Siedlung versetzt das Skript den Spieler zum Board und prüft Öffnen,
Schließen und Entfernen. Es prüft die Zivilisten und Patrouillen und fügt einer
Wache tödlichen Testschaden zu. Play neu starten, um die Szene zurückzusetzen.
In `L_PlayerTest` schießt es selbst auf die Kugel
und prüft den Schaden, den Respawn und die Zerstörung des Ziels. Bei Erfolg
erscheint `Dune Hunter PIE test passed` im Output Log. Eingabegeräte, Sichtreaktion
und Ausweichen weiterhin von Hand prüfen.

## Struktur und Zusammenarbeit

- `Source/DuneHunter/{Characters,AI,Weapons,Components,Interaction,Bounty,Core}`
- `Content/DuneHunter/{Maps,Characters,AI,Weapons,Environment,Materials,VFX,Audio,UI,Data}`
- `Tools/Scripts/`: Unreal-Python-Editor-Skripte.
- `Docs/ROADMAP.md`: Phasen, Architektur und Freigabepunkte.
- `Docs/ISSUES.md`: Vorschläge für Milestones und Issues.

Der gemeinsame Stand für die Schritte 1–7 liegt auf `main`. Die Abnahme
in UE 5.9 und die Messung der Bildrate stehen noch aus.
Asset-Präfixe folgen Allar: `BP_`, `SM_`, `SK_`, `M_`, `MI_`, `T_`, `DT_`, `ABP_`, `BT_`.
Kommentare im späteren Code sind einheitlich Englisch; Gameplay-Werte werden
über UPROPERTY/DataAssets konfiguriert.

Eine C++-Build-Action wird erst mit einem lizenzierten, passend eingerichteten
Unreal-Runner ergänzt. GitHub-Standard-Runner enthalten die Engine nicht.
