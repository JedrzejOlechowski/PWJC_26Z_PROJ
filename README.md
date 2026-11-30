# PWJC 26Z — projekt

Asocjacja punktów wielowymiarowych: program wczytuje dwa zbiory punktów A i B
i dobiera pary jeden-do-jednego o odległości nie większej niż próg R, minimalizując
sumę odległości par i kary λ za każdy punkt bez partnera.

## Wymagania

- kompilator C++20 (sprawdzone: GCC 13),
- CMake ≥ 3.16,
- Catch2 3 do testów: zainstalowany w systemie (`sudo apt install catch2`) albo, gdy go brak,
  pobierany automatycznie przez CMake przy pierwszej konfiguracji (wymaga internetu).

## Budowanie

```bash
cmake -S . -B build
cmake --build build
```

Domyślnie budowana jest wersja `Release`.

## Uruchomienie

```bash
./build/prog <fileA> <fileB> <threshold> <penalty> <output> [--mode basic|exact|local] [--threads N]
./build/prog --help
```

| Argument / opcja | Znaczenie |
|---|---|
| `fileA`, `fileB` | pliki ze zbiorami punktów |
| `threshold` | próg R, liczba skończona, R ≥ 0 |
| `penalty` | kara λ za jeden nieprzypisany punkt, liczba skończona, λ > 0 |
| `output` | plik wyniku; nie może być żadnym z plików wejściowych |
| `--mode` | `basic` (zachłanny), `exact` (optimum globalne), `local` (przeszukiwanie lokalne) |
| `--threads N` | liczba wątków obliczeniowych, N ≥ 1, domyślnie 1 |

Opcje podaje się po pięciu argumentach obowiązkowych. Przykład:

```bash
./build/prog PWJC_przyklady/data/basic_A.txt PWJC_przyklady/data/basic_B.txt 1.5 1 result.txt --mode basic
```

### Kody zakończenia

| Kod | Znaczenie |
|---|---|
| 0 | sukces, plik wyniku zapisany (także gdy `matches 0`) |
| 1 | błąd danych lub operacji plikowej, np. brak pliku, błędny format, niezgodne wymiary |
| 2 | niepoprawne argumenty programu |

Komunikat błędu trafia na `stderr` i podaje plik oraz, gdy to możliwe, numer wiersza.
Po błędzie plik wyniku nie powstaje: wynik jest zapisywany do pliku tymczasowego
i dopiero po udanym zapisie otrzymuje docelową nazwę.

## Stan realizacji

| Tryb | Stan |
|---|---|
| `basic` | gotowy: dopasowanie zachłanne, status `feasible` |
| `exact` | do zrobienia (etap 2); obecnie kończy się błędem |
| `local` | do zrobienia (etap 3); obecnie kończy się błędem |

`--threads` jest odczytywane i sprawdzane, ale do czasu etapu 3 obliczenia są jednowątkowe.
Do czasu etapu 3 domyślnym trybem jest `basic`; w wersji końcowej będzie nim `local`.

## Testy

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Testy (Catch2) sprawdzają odczyt plików, argumenty, format i zapis wyniku oraz
tryb `basic` na wszystkich 11 scenariuszach z `PWJC_przyklady/cases.csv`.
Każdy wynik solvera jest niezależnie sprawdzany przez `findMatchingErrors`
(`MatchingValidator.h`): każdy punkt dokładnie raz, pary w progu, zgodne koszty.
Program wywołuje ten sam walidator przed zapisem wyniku.

## Struktura

| Plik | Odpowiedzialność |
|---|---|
| `main.cpp` | przebieg programu: argumenty → pliki → metoda → kontrola → zapis |
| `ArgumentParser` | odczyt i walidacja argumentów linii poleceń |
| `DataLoader` | odczyt i walidacja pliku ze zbiorem punktów |
| `DataModel.h` | struktury `Point`, `Dataset`, `Match`, `MatchingResult` |
| `distances` | odległość euklidesowa |
| `BasicSolver` | tryb `basic`: dopasowanie zachłanne |
| `MatchingValidator` | niezależna kontrola poprawności wyniku |
| `ResultWriter` | format i bezpieczny zapis pliku wyniku |
| `NumberParsing` | ścisły odczyt liczb z tekstu |

## Autorzy

Jędrzej Olechowski
Piotr Kozłowski
