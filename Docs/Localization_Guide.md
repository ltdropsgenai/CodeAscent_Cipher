# CIPHER — Localization (EN / ES / FR)

All the clue/room content already exists in three languages in `/Data`:

```
CIPHER_Clues.csv      CIPHER_Rooms.csv       (EN — source)
CIPHER_Clues_ES.csv   CIPHER_Rooms_ES.csv    (ES)
CIPHER_Clues_FR.csv   CIPHER_Rooms_FR.csv    (FR)
```

Two ways to wire these up. Pick one.

## Path A — Per-culture DataTables (simplest, recommended to start)

Import each CSV as its own DataTable (`DT_Clues`, `DT_Clues_ES`, `DT_Clues_FR`, and the
three room tables). At runtime, pick the table for the current culture. Add this to
`ACipherGameMode::BeginPlay` (or expose the three tables on the GameMode BP and choose):

```cpp
FString Lang = FInternationalization::Get().GetCurrentculture()->GetTwoLetterISOLanguageName(); // "en"/"es"/"fr"
UDataTable* Clues = ClueTable;                 // EN default
if (Lang == TEXT("es")) Clues = ClueTable_ES;
else if (Lang == TEXT("fr")) Clues = ClueTable_FR;
// ...same for rooms, then ConfigureRoom(Clues, Rooms, RoomId);
```

Pros: dead simple, no gather step, easy to proofread. Cons: not the "official" pipeline;
fine for a three-language game.

## Path B — Unreal Localization Dashboard (standard pipeline)

Keep only the EN DataTables. Because the columns are `FText`, they flow through the loc
system:

1. **Tools → Localization Dashboard.** In the Game target, add cultures `es` and `fr`.
2. **Gather Text** (creates the manifest + keys from the FText in your DataTables and any
   NSLOCTEXT UI strings).
3. Open each culture, paste the translations from the `_ES` / `_FR` CSVs into the matching
   entries (or hand me the exported `.po` and I'll fill the `msgstr`s and send them back).
4. **Compile Text.** Ship. `r.Culture` / device language selects it at runtime.

## UI strings not in the DataTables

These live in code/widgets (use `NSLOCTEXT("Cipher", "<Key>", "<EN>")` in C++/UMG, then
translate via Path B — or just hardcode per-culture in your widgets for now). Here's the
full set so you don't have to dig them out of the old build:

| Key | EN | ES | FR |
|---|---|---|---|
| SeasonLabel | SEASON 1 · DEAD AIR | TEMPORADA 1 · SILENCIO EN EL AIRE | SAISON 1 · SILENCE RADIO |
| Intro_Look | You drag yourself upright. The room swims, then holds still. | Te incorporas con esfuerzo. La sala gira y luego se aquieta. | Tu te redresses péniblement. La pièce tangue, puis se fige. |
| Intro_TryDoor | Get out. Try the door. | Sal de aquí. Prueba la puerta. | Sors d'ici. Essaie la porte. |
| Intro_DoorTitle | The Door | La puerta | La porte |
| Intro_DoorText | The handle won't turn. A keypad blinks awake beside it — six empty boxes. A six-letter callsign. You don't remember it… but this room might. | El picaporte no gira. A su lado despierta un teclado: seis casillas vacías. Un distintivo de seis letras. No lo recuerdas… pero esta sala quizá sí. | La poignée refuse de tourner. Un clavier s'allume à côté — six cases vides. Un indicatif de six lettres. Tu ne t'en souviens pas… mais cette pièce, peut-être. |
| Intro_SearchCta | Search the room | Registra la sala | Fouille la pièce |
| Intro_Clue | Something on the wall catches your eye. | Algo en la pared llama tu atención. | Quelque chose sur le mur attire ton regard. |
| Door_Granted | ACCESS GRANTED | ACCESO CONCEDIDO | ACCÈS AUTORISÉ |
| Lock_Prompt | Arrange the callsign. | Ordena el indicativo. | Compose l'indicatif. |
| Lock_Wrong | The bolts don't move. Wrong word. | Los cerrojos no ceden. Palabra incorrecta. | Les verrous ne bougent pas. Mauvais mot. |
| Lock_Submit | Release | Liberar | Ouvrir |
| Decrypts_Title | Decrypts | Descifrados | Déchiffrages |
| Decrypts_Sweep | Signal sweep | Barrido de señal | Balayage du signal |
| Decrypts_Full | Full sweep | Barrido completo | Balayage complet |
| Reveal_Tag | MEMORY RESTORED | MEMORIA RESTAURADA | MÉMOIRE RESTAURÉE |
| Reveal_Title | IT WAS YOU | ERAS TÚ | C'ÉTAIT TOI |
| Corridor_Cta | Descend | Descender | Descendre |

(The long "memory fragment" and reveal-body paragraphs also exist in all three languages
in the old build — say the word and I'll drop them in as a `DT_Fragments` table or as
Level-Sequence subtitles.)
