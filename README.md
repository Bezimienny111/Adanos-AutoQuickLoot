# AutoQuickLoot 0.1.2

[Polski](#polski) · [English](#english)

## Polski

[**← Wróć do centrum pobierania**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#polski)

[**🐞 Zgłoś błąd na Discordzie**](https://discord.gg/hP2g4MQS5T) · Podaj nazwę wtyczki i numery wersji gry, Core oraz wtyczki. Opisz, jak odtworzyć problem.

W **F6** kliknij **Auto**, **PL** lub **EN** w nagłówku dowolnej zakładki. Core 0.1.21 od razu zmieni język wtyczek i zapisze wybór w `AdanosCore.ini`. Tryb Auto korzysta z języka tekstów gry.

Wersja testowa dla Adanosa 1.3.1 (1e5bb572) x64 i Core 0.1.13. Wypakuj archiwum obok `adanos.exe`. Plik `AdanosPlugins/AutoQuickLoot.dll` działa samodzielnie z Core i ReShade. VobLocator i ItemMapa są opcjonalne.

## Sterowanie

| Klawisz | Działanie |
|---|---|
| **Średnik** | Zbierz raz z okolicy bez wskazywania celu. |
| **Shift + średnik** | Włącz lub wyłącz stałe zbieranie. Działa lewy i prawy Shift. |
| **PPM** | Adanos obsługuje wskazany cel. Opcjonalnie można dodać zbieranie z okolicy przy wolnych rękach poza walką. |
| **F6 → Loot** | Ustaw skróty, promień od 1 do 20 m, kategorie, blokady i komunikat na ekranie. |

Automat startuje wyłączony. Po włączeniu sprawdza okolicę co pół sekundy, maksymalnie osiem udanych interakcji na cykl. Zaczyna od najbliższych obiektów w promieniu 7,5 m. Uwzględnia położenie ciała po upadku. Podczas pauzy, dialogu i w panelach wtyczek zbieranie jest wstrzymane. Po zamknięciu panelu lub wczytaniu świata aktywny automat może wznowić pracę.

Zmiany w F6 zapisują się w `AutoQuickLoot.ini` przy grze. Aby ustawić wyjątki, wpisz w sekcji `[Main]` nazwy wewnętrzne, np. `IgnoredItems=It_Bradley_SlaveList;It_Gold;`. Domyślnie pomijana jest lista niewolników Bradleya. Po ręcznej edycji uruchom grę ponownie. Wzór zawiera plik `AutoQuickLoot.ini.example`.

## Diagnostyka

Od Core 0.1.13 obsługa jest wykonywana na wątku gry także przy generowaniu klatek. Gdy automat jest włączony, jego nazwa powinna pozostać widoczna przy aktywnych komunikatach. Blokada interakcji, brak kontroli nad bohaterem, niedostępne dane świata i brak widoczności mają osobne komunikaty. W AdanosPlugins.log szukaj wpisów AutoQuickLoot z active=1. Nazwa „AutoLoot” oznacza włączony automat. O wyniku zbierania świadczy zmiana ekwipunku.

## Ochrona przed kradzieżą

Tryb **Gra** reaguje na wykrycie obserwatora przez Adanosa. Pomija luźne przedmioty poza typem 17. **Gra + 10 m** dodatkowo sprawdza obecność postaci w pobliżu bohatera albo rzeczy. Może blokować łup również przy towarzyszu. **Wył.** pozostawia ocenę kradzieży grze. Ustawienie dotyczy zbierania z okolicy. Zwykły PPM działa według zasad Adanosa. Żaden tryb nie gwarantuje braku reakcji NPC.

## Porównanie ze Script_QuickLoot do G3

| Funkcja | Obsługa |
|---|---|
| QuickLoot wskazanego celu i skrzynie | Wbudowane funkcje Adanosa. Moduł nie przejmuje PPM ani nie zmienia reguł zamków. |
| Area Looting i AutoLoot | Osobne skróty, opcjonalny PPM, odległość od postaci, sortowanie, lista wyjątków, test widoczności z dwóch wysokości. |
| Przedmioty, rośliny i stosy | Moduł zleca podniesienie grze. Ilość i komunikaty obsługuje silnik. |
| Ciała i powaleni | Tylko postacie oznaczone przez grę do przeszukania. Gra generuje ekwipunek i przenosi zawartość. Powaleni wymagają osobnego sprawdzenia. |
| Walka, zajęte ręce, przemiana | Domyślnie blokują automat i skrót jednorazowy. Osobne opcje w F6. |
| Wskaźnik aktywności | Tekst na pasku HUD zamiast konfigurowalnej ikony z G3. |
| Ograniczenia | Brak osobnego okradania śpiących, wydobywania rudy, kopania skarbów, otwierania wytrychem i zaklęciem przez moduł. Brak pełnego odpowiednika stref AI, kategorii i filtra pocisków G3. |

## Pierwszy test

Użyj osobnego zapisu. Sprawdź średnik przy roślinie i luźnym stosie. Porównaj stan ekwipunku, następnie włącz automat i podejdź do ciała. Sprawdź też przeszkodę, rzecz przy NPC i powrót z F7. Po wyłączeniu automatu sprawdź zwykły PPM. Żeby wyłączyć moduł całkowicie, przy zamkniętej grze dopisz `.off` do nazwy DLL. Cofnięcie zmian w ekwipunku wymaga wczytania wcześniejszego zapisu.

## Budowanie

Uruchom `build.ps1` w Windows z MSVC x64 i SDK 0.1.21. Skrypt kompiluje DLL i wykonuje testy reguł. `release.ps1` przygotowuje ZIP dla gracza. Testy poza grą nie potwierdzają działania natywnych interakcji.

[**← Wróć do centrum pobierania**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#polski)

## English

[**← Back to the download center**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#english)

[**🐞 Report a bug on Discord**](https://discord.gg/hP2g4MQS5T) · Include your Adanos and Core versions, the plugin name and version, and steps to reproduce the issue.

Close the game. Install [Adanos Core 0.1.23](https://github.com/Bezimienny111/Adanos-Core) with compatible ReShade on Adanos 1.3.1 (1e5bb572), Windows x64. Keep any existing ReShade files. Place `AdanosPlugins/AutoQuickLoot.dll` in the folder containing `adanos.exe` and start the game normally. F6 saves changes to `AutoQuickLoot.ini` beside the executable.

In **F6**, click **Auto**, **PL** or **EN** at the top of any tab. Core switches the plugin language immediately and saves your choice in `AdanosCore.ini`. Auto follows the game text language.

Try this on a separate save first. Press **semicolon** to loot nearby objects once. **Shift + semicolon** toggles automatic collection. Automatic collection starts off. Change both shortcuts under **F6 → Loot** if your keyboard layout uses different keys.

The default radius is 7.5 m, adjustable from 1 to 20 m. Automatic mode checks nearby objects every half second and collects up to eight per cycle. Combat, full hands and transformations block collection by default. Collection pauses during dialogue, game pauses and plugin menus. Right-click still performs the game's interaction and can optionally collect nearby items.

**Theft protection** can use game checks or add a 10 m NPC check. Companions may also block collection. NPCs can still react to theft. For exclusions, add internal item IDs in `[Main]`, for example `IgnoredItems=It_Bradley_SlaveList;It_Gold;`. Restart after editing. Check inventory changes to confirm collection.

To disable the plugin, close the game and append `.off` to the DLL name. For a source build, place the Adanos-Core repository beside this project and run `.\build.ps1` with Visual Studio 2022 x64 C++ tools and the Windows SDK installed.

[**← Back to the download center**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#english)

## Licencja / License

Własny kod projektu udostępniamy na [Mozilla Public License 2.0](https://github.com/Bezimienny111/Adanos-AutoQuickLoot/blob/main/LICENSE). [Kod źródłowy](https://github.com/Bezimienny111/Adanos-AutoQuickLoot) jest dostępny na GitHubie. Wybierz tag zgodny z numerem wydania.

Original project code is licensed under the [Mozilla Public License 2.0](https://github.com/Bezimienny111/Adanos-AutoQuickLoot/blob/main/LICENSE). Get the [source code](https://github.com/Bezimienny111/Adanos-AutoQuickLoot) from the tag matching your release.
