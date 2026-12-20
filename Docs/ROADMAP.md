# Roadmap

## Phase 1 — spielbare Testumgebung

Jeder Schritt benötigt einen eigenen Feature-Branch/PR und danach das OK des
Auftraggebers. Die Anleitung für die Spieltests steht in der [README](../README.md).

| Schritt | Branch | Lieferumfang |
| --- | --- | --- |
| 1 | feature/repo-setup | Gitignore, LFS, README, Ordner, Roadmap und Issue-Vorschläge |
| 2 | feature/player-input | Third-Person-C++-Template, bestätigte UE-Version, Kamera, Enhanced Input für Tastatur/Maus und Gamepad; Sprinten, Ducken, Schulterzielen |
| 3 | feature/blaster-health | Health- und Weapon-Komponenten, Hitscan mit sichtbarem Bolzen, Schaden, Tod und Respawn |
| 4 | feature/desert-greybox | Python-Mapgenerator, World Partition prüfen, 5–8 Häuser (mindestens 2 begehbar), Cantina-Innenraum, Sand, Dünenrand, Felsen, Props, zwei Sonnen, Materialien, Spawnpunkte und Splines |
| 5 | feature/civilian-ai | 6–10 Zivilisten mit Wegpunkten, Cantina-Sitzen, Umdrehen und Ausweichen |
| 6 | feature/trooper-ai | 4–6 Soldaten mit eigenem Design; BT/Blackboard, Sicht/Gehör, Patrouille → Misstrauisch → Kampf → Suche; EQS für Deckungssuche |
| 7 | feature/bounty-board | Interaction- und Bounty-Komponenten, Board in der Cantina, Zielliste aus DataTable, integrierter Test |

### Architektur und Art

Gameplay in C++, Feintuning über Blueprints/DataAssets. Komponenten:
`UHealthComponent`, `UWeaponComponent`, `UInteractionComponent`, `UBountyComponent`.
Schadens- und Fähigkeitsgrenzen so kapseln, dass GAS später nachrüstbar bleibt.
Alle Fraktions- und Ortsnamen über stabile IDs aus `DT_Names` beziehen;
Arbeitsnamen nur als austauschbare Daten behandeln. Eigene Entwürfe, keine
Nachbauten geschützter Figuren, Rüstungen oder Logos.

Mit Schritt 4 entstehen `Docs/ASSETS.md` (konkrete Asset-Quelle, Lizenzversion,
Nutzungs-/Weitergaberechte und Nachweis pro Asset) und `Docs/ART_BRIEFS.md`
(Spieler, Soldaten, Zivilisten, Häuser und Cantina).
Master-Materialien: `M_Sand`, `M_Adobe`, `M_Metal_Armor` mit Instances.
Keine pauschale Annahme, dass Fab/Megascans/Mixamo-Inhalte frei weiterverteilbar sind.

### Abnahme

- Frischer Clone inklusive LFS und fehlerfreier Development-Editor-Build.
- Siedlung und Cantina begehbar, Board zeigt die Zielliste.
- Zivilisten bewegen sich glaubwürdig, Soldaten patrouillieren und kämpfen.
- Beide Seiten können Schaden erleiden und sterben; Spieler respawnt am Start.
- 60 FPS auf einem noch zu benennenden Mittelklasse-PC mit dokumentierter
  Auflösung, Grafikstufe und Teststrecke in einem paketierten Build messen.

## Spätere Phasen — nur Planung

2. Jetpack und vollständige Kopfgeld-Missionen mit Zielverfolgung.
3. Fesseln, Lebend-oder-tot-Mechanik, Fraktionsruf und Dialoge.
4. Raumschiff als Hub, mehrere Planeten und fahrbarer Speeder.

Reihenfolge und Umfang werden nach Phase 1 neu priorisiert.
