# 10xcards for Anbernic

Prosta aplikacja do fiszek (flashcards) dla urządzeń Anbernic i innych przenośnych konsol opartych na Linuksie. Aplikacja została zaprojektowana do nauki poprzez testy jednokrotnego wyboru.

![image](https://github.com/user-attachments/assets/b8333333-e8e0-43f1-a1d2-06b4b457e50c)

## Funkcje

- Wczytywanie talii kart z plików w formacie JSON.
- Wyświetlanie pytań z czterema możliwymi odpowiedziami.
- **Losowa kolejność odpowiedzi** przy każdym wyświetleniu karty, aby zapobiec uczeniu się na pamięć ich położenia.
- Wskazywanie poprawnej (zielona) i błędnie wybranej (czerwona) odpowiedzi.
- Możliwość tasowania całej talii w dowolnym momencie.
- Intuicyjny interfejs z podpowiedziami sterowania na ekranie.

## Sterowanie

Sterowanie zostało zaprojektowane z myślą o typowym układzie przycisków na konsolach przenośnych.

- **Przyciski (Y), (X), (B), (A)**: Bezpośredni wybór jednej z czterech odpowiedzi. Odpowiedni przycisk jest wyświetlony wewnątrz ramki z odpowiedzią.
- **Przycisk START**: Tasowanie całej talii i powrót do pierwszej karty.
- **Przycisk MENU**: Wyjście z gry.
- Po udzieleniu odpowiedzi, naciśnięcie dowolnego z przycisków (Y, X, B, A) powoduje przejście do następnej karty.

### Techniczne Mapowanie Klawiszy (SDL Joystick API)

Poniżej znajduje się dokładne mapowanie przycisków konsoli na kody odczytywane przez bibliotekę SDL, które zostało zaimplementowane w kodzie źródłowym (`src/Game.cpp`).

- **Przyciski Akcji:**
    - `A`: `Joy Button 0`
    - `B`: `Joy Button 1`
    - `Y`: `Joy Button 2`
    - `X`: `Joy Button 3`
- **Przyciski Funkcyjne:**
    - `START`: `Joy Button 7`
    - `MENU`: `Joy Button 13`
    - `SELECT`: `Joy Button 6` (obecnie nieużywany)
- **Przyciski Boczne (Shoulders):**
    - `L1`: `Joy Button 4` (obecnie nieużywany)
    - `R1`: `Joy Button 5` (obecnie nieużywany)
    - `L2`: `Joy Button 10` (obecnie nieużywany)
    - `R2`: `Joy Button 11` (obecnie nieużywany)
- **D-Pad (Hat Switch):**
    - `Góra`: `Joy Hat 0, Wartość 1`
    - `Dół`: `Joy Hat 0, Wartość 4`
    - `Lewo`: `Joy Hat 0, Wartość 8`
    - `Prawo`: `Joy Hat 0, Wartość 2`

## Format Talii (JSON)

Aby stworzyć własną talię, utwórz plik `.json` (np. `moje_fiszki.json`) w katalogu `data` i umieść w nim treść w poniższym formacie:

```json
{
  "name": "Moja Własna Talia",
  "cards": [
    {
      "id": 1,
      "question": "Jakie jest stolica Polski?",
      "answers": [
        "Warszawa",
        "Kraków",
        "Gdańsk",
        "Poznań"
      ],
      "correctAnswerIndex": 0
    },
    {
      "id": 2,
      "question": "Ile to jest 2 + 2 * 2?",
      "answers": [
        "8",
        "4",
        "6",
        "2"
      ],
      "correctAnswerIndex": 2
    }
  ]
}
```
- `name`: Nazwa Twojej talii.
- `cards`: Lista wszystkich kart.
- `question`: Tekst pytania.
- `answers`: Lista **dokładnie czterech** odpowiedzi w formie tekstowej.
- `correctAnswerIndex`: Numer (indeks) poprawnej odpowiedzi z listy `answers`. Pamiętaj, że liczenie zaczyna się od 0 (czyli 0 to pierwsza odpowiedź, 1 to druga itd.).

Aby aplikacja wczytała Twoją talię, musisz zmienić nazwę pliku w kodzie źródłowym (`src/Game.cpp`, w funkcji `Game::init`).

## Budowanie ze Źródeł

Do kompilacji projektu na system Windows dla konsoli Anbernic (system oparty na Linuksie ARM) wymagane jest środowisko **WSL (Windows Subsystem for Linux)**.

### Krok 1: Instalacja WSL i Ubuntu 22.04 LTS
1. Otwórz PowerShell jako Administrator.
2. Wpisz polecenie: `wsl --install`. To polecenie automatycznie zainstaluje domyślną dystrybucję Ubuntu.
   - **Ważne**: Jeśli domyślnie zainstalowała się inna wersja niż **Ubuntu 22.04 LTS**, odinstaluj ją i pobierz właściwą wersję z Microsoft Store. Jest to kluczowe dla kompatybilności pakietów.
3. Po instalacji uruchom Ubuntu z Menu Start i skonfiguruj swoją nazwę użytkownika oraz hasło.

### Krok 2: Konfiguracja Repozytoriów dla Architektury ARM
1. Uruchom terminal Ubuntu 22.04.
2. Włącz obsługę architektury `armhf`:
   ```bash
   sudo dpkg --add-architecture armhf
   ```
3. Zaktualizuj plik ze źródłami pakietów, aby system mógł znaleźć biblioteki dla ARM. Wklej całą poniższą komendę do terminala:
   ```bash
   sudo tee /etc/apt/sources.list > /dev/null <<'EOF'
   # Repozytoria dla standardowej architektury PC (amd64)
   deb [arch=amd64] http://archive.ubuntu.com/ubuntu/ jammy main restricted universe multiverse
   deb [arch=amd64] http://archive.ubuntu.com/ubuntu/ jammy-updates main restricted universe multiverse
   deb [arch=amd64] http://archive.ubuntu.com/ubuntu/ jammy-backports main restricted universe multiverse
   deb [arch=amd64] http://security.ubuntu.com/ubuntu/ jammy-security main restricted universe multiverse

   # Repozytoria "Ports" dla architektury ARM (armhf)
   deb [arch=armhf] http://ports.ubuntu.com/ubuntu-ports/ jammy main restricted universe multiverse
   deb [arch=armhf] http://ports.ubuntu.com/ubuntu-ports/ jammy-updates main restricted universe multiverse
   deb [arch=armhf] http://ports.ubuntu.com/ubuntu-ports/ jammy-backports main restricted universe multiverse
   deb [arch=armhf] http://ports.ubuntu.com/ubuntu-ports/ jammy-security main restricted universe multiverse
   EOF
   ```
4. Zaktualizuj listę pakietów, aby uwzględnić nowe źródła:
   ```bash
   sudo apt update
   ```

### Krok 3: Instalacja Narzędzi Deweloperskich
1. Zainstaluj wszystkie wymagane narzędzia i biblioteki za pomocą jednego polecenia:
   ```bash
   sudo apt install build-essential g++-arm-linux-gnueabihf cmake libsdl2-dev:armhf libsdl2-ttf-dev:armhf
   ```
   W trakcie instalacji potwierdź, wpisując `Y`.

### Krok 4: Budowanie Projektu
1. Otwórz terminal Ubuntu.
2. Wklej i wykonaj poniższe, jedno złączone polecenie. Zbuduje ono projekt i umieści gotowe pliki w folderze `build_anbernic`:
   ```bash
   cd "/mnt/c/Users/karol/Documents/0 Repozytoria GitHub/10xcards_Game" && \
   rm -rf build_anbernic && \
   cmake -S . -B build_anbernic -DCMAKE_TOOLCHAIN_FILE=anbernic-wsl-toolchain.cmake && \
   cmake --build build_anbernic
   ```
3. Po zakończeniu kompilacji, przejdź do folderu projektu w Eksploratorze Plików Windows:
   `C:\Users\karol\Documents\0 Repozytoria GitHub\10xcards_Game\build_anbernic`
4. Skopiuj plik wykonywalny `10xcards_anbernic` oraz cały folder `data` na kartę SD swojej konsoli.


## Technologia

- **Język:** C++17
- **Grafika i Wejście:** SDL2, SDL2_ttf
- **Parsowanie JSON:** nlohmann/json
- **System Budowania:** CMake
