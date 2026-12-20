# Dune Hunter

Eigenständiges Third-Person-Sci-Fi-Western-Spiel mit Unreal Engine 5, C++ und Blueprints.
Phase 1: eine begehbare Wüstensiedlung mit Cantina, Zivilisten, Patrouillen,
Blaster-Kampf und einem Bounty Board. Alle Figuren, Rüstungen, Namen und Logos
werden eigenständig gestaltet.

## Aktueller Stand

Schritt 1 enthält ausschließlich Repository-Konfiguration, Ordner und Planung.
Es gibt noch keine `.uproject`, Template-Assets oder spielbare Map.
Der Unreal Editor ist in der aktuellen Cloud-Umgebung nicht installiert.
Ein erfolgreicher UE-Build oder Editor-Test wird daher noch nicht behauptet.

## Voraussetzungen und UE-Version

Verwende die aktuelle stabile UE-5.x-Version aus dem Epic Games Launcher,
keine Preview. Die genaue Version muss bei der erstmaligen Erstellung des
Third-Person-C++-Projekts bestätigt und hier samt Patch-Version festgeschrieben
werden; sie wurde in dieser Umgebung noch nicht verifiziert.
Alle Beteiligten verwenden danach diese Version. Unter Windows außerdem die
für diese UE-Version von Epic unterstützte Visual-Studio-2022-C++-Toolchain
mit Windows SDK installieren. Git und Git LFS werden benötigt.

## Git und LFS

Nach Installation von Git LFS, vor dem ersten Klonen:

```sh
git lfs install
git clone https://github.com/theslasher5g/dune-hunter.git
cd dune-hunter
git lfs pull
git lfs ls-files
```

Das öffentliche Repository ist `theslasher5g/dune-hunter`.
Aktuell enthält dieses Setup keine Binärassets, daher ist `git lfs ls-files` leer.
`.gitattributes` erfasst die vereinbarten Binärformate; `.gitignore` hält generierte
Engine-Daten aus Git heraus. Eigene Plugin-Binärdateien müssen bei Bedarf gezielt
freigegeben werden. Keine fremden Assets ohne dokumentierte Weitergaberechte committen.

## Erstmalige Projekterstellung (nach Freigabe von Schritt 1)

1. Im Unreal Project Browser **Games → Third Person → C++**, Projektname
   `DuneHunter`, erstellen. Zunächst einen separaten temporären Projektordner wählen.
2. `.uproject`, `Config`, `Source` und benötigte Template-Inhalte aus `Content`
   in dieses Repository übernehmen; vorhandene Dateien prüfen und zusammenführen.
   Generierte Binaries/Intermediate/Saved nicht übernehmen.
3. Enhanced Input im Projekt prüfen. Erstmalige Testmap als **Open World** anlegen
   und World Partition in World Settings prüfen. Eine leere Ordnerstruktur aktiviert
   World Partition noch nicht. Die automatisch erzeugten `__ExternalActors__` und
   `__ExternalObjects__` müssen ebenfalls versioniert werden.
4. UE-Version hier festschreiben und `.uproject`-EngineAssociation übernehmen.

## Bauen und im Editor prüfen

Sobald das UE-Projekt vorhanden ist: Rechtsklick auf `DuneHunter.uproject` →
**Generate Visual Studio project files**, Solution öffnen und
**Development Editor / Win64**, Ziel `DuneHunterEditor`, bauen.
Anschließend `.uproject` öffnen und Play drücken, um den Template-Start zu prüfen.
Gameplay-Eingaben folgen in Schritt 2, die Siedlung in Schritt 4.

Für Schritt 1 genügt die Git-Prüfung:

```sh
git check-ignore Binaries/Test.dll Intermediate/Test.obj Saved/Test.log
git check-attr filter -- Content/DuneHunter/Maps/Test.umap
git diff --check
```

Erwartet: alle drei generierten Pfade ignoriert, `.umap` mit `filter: lfs`,
keine Whitespace-Fehler. Es gibt in Schritt 1 noch nichts im Editor zu spielen.

## Struktur und Zusammenarbeit

- `Source/DuneHunter/{Characters,AI,Weapons,Components,Interaction,Bounty,Core}`
- `Content/DuneHunter/{Maps,Characters,AI,Weapons,Environment,Materials,VFX,Audio,UI,Data}`
- `Tools/Scripts/`: spätere Unreal-Python-Editor-Skripte.
- `Docs/ROADMAP.md`: Phasen, Architektur und Freigabepunkte.
- `Docs/ISSUES.md`: Vorschläge für Milestones und Issues.

`main` bleibt stabil. Jeder Arbeitsschritt bekommt einen `feature/*`-Branch und
einen kleinen PR mit Änderungen, Prüfung und bekannten Grenzen. Nach jedem
Schritt ist ein ausdrückliches OK nötig, bevor der nächste beginnt.
Asset-Präfixe folgen Allar: `BP_`, `SM_`, `SK_`, `M_`, `MI_`, `T_`, `DT_`, `ABP_`, `BT_`.
Kommentare im späteren Code sind einheitlich Englisch; Gameplay-Werte werden
über UPROPERTY/DataAssets konfiguriert.

Eine C++-Build-Action wird erst mit einem lizenzierten, passend eingerichteten
Unreal-Runner ergänzt. GitHub-Standard-Runner enthalten die Engine nicht.
