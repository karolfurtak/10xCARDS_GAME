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

**Zainstalowana wersja:** Ubuntu 22.04 LTS (Jammy Jellyfish)

**Proces instalacji:**
1. Otwórz PowerShell jako Administrator.
2. Wpisz polecenie: `wsl --install`. To polecenie automatycznie zainstaluje domyślną dystrybucję Ubuntu.
   - **Ważne**: Jeśli domyślnie zainstalowała się inna wersja niż **Ubuntu 22.04 LTS**, odinstaluj ją i pobierz właściwą wersję z Microsoft Store. Jest to kluczowe dla kompatybilności pakietów.
3. Po instalacji uruchom Ubuntu z Menu Start i skonfiguruj swoją nazwę użytkownika oraz hasło.

**Dlaczego konieczna była reinstalacja Ubuntu 22.04 LTS:**

Podczas pierwotnej instalacji domyślnie zainstalowała się nowsza wersja Ubuntu (np. Ubuntu 24.04), która powodowała następujące problemy:

- **Błędy kompatybilności pakietów:** Niektóre pakiety wymagane do kompilacji dla architektury ARM (armhf) nie były dostępne lub miały niekompatybilne wersje w nowszej dystrybucji.
- **Błędy podczas instalacji narzędzi deweloperskich:** Polecenie `sudo apt install build-essential g++-arm-linux-gnueabihf cmake libsdl2-dev:armhf libsdl2-ttf-dev:armhf` kończyło się błędami zależności lub brakującymi pakietami dla architektury armhf.
- **Problemy z repozytoriami:** Repozytoria "Ports" dla architektury ARM (armhf) w nowszej wersji Ubuntu nie były w pełni skonfigurowane lub zawierały niekompatybilne wersje bibliotek.

**Rozwiązanie - Reinstalacja:**
1. Odinstalowano nieprawidłową wersję Ubuntu z systemu Windows.
2. Pobrano i zainstalowano **Ubuntu 22.04 LTS** bezpośrednio z Microsoft Store.
3. Po reinstalacji wszystkie pakiety i narzędzia zainstalowały się poprawnie bez błędów.

**Uwaga:** Ubuntu 22.04 LTS jest wersją długoterminowego wsparcia (LTS), która zapewnia stabilność i pełną kompatybilność z narzędziami cross-compilacji dla architektury ARM.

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

**⚠️ WAŻNE:** Poniższe polecenia muszą być wykonywane w terminalu **WSL (Ubuntu/bash)**, a **NIE** w PowerShell Windows. PowerShell nie rozpoznaje składni `&&` używanej w bash.

**Opcja A: Użycie skryptu PowerShell (NAJPROSTSZE dla Cursor/VS Code)**

Jeśli używasz Cursor lub VS Code i polecenia CMake się zawieszają, użyj gotowego skryptu PowerShell:

1. Otwórz terminal PowerShell w Cursor (Ctrl + ` lub Terminal → New Terminal)
2. Uruchom skrypt:
   ```powershell
   .\build_anbernic.ps1
   ```

Skrypt automatycznie:
- Sprawdzi dostępność WSL
- Uruchomi kompilację w środowisku WSL
- Wyświetli wynik i lokalizację pliku wykonywalnego

**Alternatywnie w Cursor/VS Code:**
- Naciśnij **Ctrl+Shift+P** (lub **F1**)
- Wpisz **"Tasks: Run Task"**
- Wybierz **"Build Anbernic (ARM) via WSL"**

**Opcja B: Uruchomienie bezpośrednio w terminalu Ubuntu (ZALECANE dla ręcznej kompilacji)**

**Jak otworzyć terminal Ubuntu (zewnętrzna konsola):**
1. Naciśnij klawisz **Windows** na klawiaturze
2. Wpisz **"Ubuntu"** lub **"Ubuntu 22.04"**
3. Kliknij na aplikację **Ubuntu** lub **Ubuntu 22.04** w wynikach wyszukiwania
4. Otworzy się nowe okno terminala Ubuntu (to jest zewnętrzna konsola, nie PowerShell!)
   - Może to zająć kilka sekund przy pierwszym uruchomieniu

**Alternatywnie:**
- Możesz również znaleźć Ubuntu w Menu Start → Wszystkie aplikacje → Ubuntu
- Lub użyć skrótu klawiszowego **Windows + R**, wpisać `ubuntu` i nacisnąć Enter
- Lub użyć skrótu klawiszowego **Windows + X**, wybrać **"Terminal"** lub **"Windows Terminal"**, a następnie kliknąć strzałkę w dół obok zakładki i wybrać **"Ubuntu"** lub **"Ubuntu 22.04"**

**Jeśli terminal Ubuntu się nie otwiera lub pokazuje błąd:**
Spróbuj najpierw uruchomić dystrybucję z PowerShell (jako Administrator):
```powershell
wsl -d Ubuntu-22.04
```
Po uruchomieniu, zamknij to okno i spróbuj ponownie otworzyć Ubuntu z Menu Start.

**Jak przejść do ścieżki projektu w terminalu Ubuntu:**

Po otwarciu terminala Ubuntu zobaczysz prompt podobny do:
```
karol@ProArthome:~$
```

Aby przejść do katalogu projektu, wykonaj polecenie:
```bash
cd "/mnt/c/Users/karol/Documents/0 Repozytoria GitHub/10xcards_Game"
```

Po wykonaniu tego polecenia, prompt zmieni się na:
```
karol@ProArthome:/mnt/c/Users/karol/Documents/0 Repozytoria GitHub/10xcards_Game$
```

**Uwaga:** W WSL ścieżki Windows są dostępne pod `/mnt/c/`, gdzie `c` odpowiada dyskowi `C:` w Windows. Spacje w nazwie katalogu (np. "0 Repozytoria GitHub") wymagają użycia cudzysłowów wokół całej ścieżki.

**Po przejściu do katalogu projektu, wykonaj poniższe polecenia do budowania:**
   ```bash
   rm -rf build_anbernic
   cmake -S . -B build_anbernic -DCMAKE_TOOLCHAIN_FILE=anbernic-wsl-toolchain.cmake
   cmake --build build_anbernic
   ```

**⚠️ WAŻNE:** Ostatnie polecenie `cmake --build build_anbernic` jest **konieczne** do faktycznej kompilacji projektu. Polecenie `cmake -S . -B build_anbernic` tylko konfiguruje projekt, ale nie kompiluje go. Musisz uruchomić `cmake --build build_anbernic`, aby rozpocząć proces kompilacji.

**Alternatywnie, możesz wykonać wszystkie polecenia w jednej linii:**
   ```bash
   cd "/mnt/c/Users/karol/Documents/0 Repozytoria GitHub/10xcards_Game" && \
   rm -rf build_anbernic && \
   cmake -S . -B build_anbernic -DCMAKE_TOOLCHAIN_FILE=anbernic-wsl-toolchain.cmake && \
   cmake --build build_anbernic
   ```

**Opcja C: Uruchomienie z PowerShell (przez WSL)**
Jeśli chcesz używać PowerShell ręcznie, musisz najpierw uruchomić WSL. W PowerShell wykonaj **jedną z poniższych opcji**:

   **Wersja 1 - Jedna linia (zalecana):**
   ```powershell
   wsl bash -c "cd '/mnt/c/Users/karol/Documents/0 Repozytoria GitHub/10xcards_Game' && rm -rf build_anbernic && cmake -S . -B build_anbernic -DCMAKE_TOOLCHAIN_FILE=anbernic-wsl-toolchain.cmake && cmake --build build_anbernic"
   ```

   **Wersja 2 - Krok po kroku:**
   ```powershell
   wsl
   ```
   Po uruchomieniu WSL, wykonaj w terminalu Ubuntu:
   ```bash
   cd "/mnt/c/Users/karol/Documents/0 Repozytoria GitHub/10xcards_Game"
   rm -rf build_anbernic
   cmake -S . -B build_anbernic -DCMAKE_TOOLCHAIN_FILE=anbernic-wsl-toolchain.cmake
   cmake --build build_anbernic
   ```
   **⚠️ WAŻNE:** Pamiętaj, że polecenie `cmake --build build_anbernic` jest **konieczne** do faktycznej kompilacji projektu. Polecenie `cmake -S . -B build_anbernic` tylko konfiguruje projekt, ale nie kompiluje go.

   **⚠️ UWAGA:** Nie kopiuj poleceń bash bezpośrednio do PowerShell - użyj jednej z powyższych opcji!

**Rozwiązywanie problemów z WSL:**

Jeśli widzisz błąd **"Nie można uruchomić dystrybucji. Kod błędu: 5"** lub **"Wsl/Service/CreateInstance/E_FAIL"**, wykonaj następujące kroki w podanej kolejności:

**Krok 1: Sprawdź status WSL**
   ```powershell
   wsl --status
   ```

**Krok 2: Sprawdź zainstalowane dystrybucje**
   ```powershell
   wsl --list --verbose
   ```
   Upewnij się, że dystrybucja jest zainstalowana i widoczna na liście.

**Krok 3: Zrestartuj usługę WSL (wymaga uprawnień administratora) - WAŻNE dla błędu 5!**
   
   **To jest kluczowe rozwiązanie dla błędu "Kod błędu: 5" lub "Wsl/Service/CreateInstance/E_FAIL":**
   
   **Jeśli błąd występuje nawet przy otwieraniu Ubuntu z Menu Start, wykonaj następujące kroki:**
   
   1. Kliknij prawym przyciskiem myszy na **Start** → wybierz **"Windows PowerShell (Administrator)"** lub **"Terminal (Administrator)"**
   2. Najpierw sprawdź, jakie usługi WSL są dostępne:
   ```powershell
   Get-Service | Where-Object {$_.Name -like "*wsl*" -or $_.Name -like "*lxss*" -or $_.DisplayName -like "*Linux*"}
   ```
   
   3. **Zrestartuj usługę WSL** (w Twoim systemie nazywa się `WSLService`):
   ```powershell
   # Zatrzymaj wszystkie dystrybucje WSL
   wsl --shutdown
   ```
   Poczekaj 15-20 sekund, a następnie:
   ```powershell
   # Zrestartuj usługę WSL (użyj nazwy znalezionej w kroku 2, prawdopodobnie "WSLService")
   Restart-Service WSLService
   ```
   Lub jeśli usługa ma inną nazwę:
   ```powershell
   # Zatrzymaj usługę
   Stop-Service WSLService
   ```
   Poczekaj 5 sekund, a następnie:
   ```powershell
   # Uruchom usługę ponownie
   Start-Service WSLService
   ```
   
   4. Sprawdź status usługi:
   ```powershell
   Get-Service WSLService
   ```
   Status powinien pokazywać "Running". Poczekaj 10 sekund, a następnie spróbuj ponownie:
   ```powershell
   wsl -d Ubuntu-22.04
   ```
   
   5. **Jeśli powyższe nie działa**, spróbuj:
   ```powershell
   # Zatrzymaj wszystkie dystrybucje WSL
   wsl --shutdown
   ```
   Poczekaj 15-20 sekund, a następnie:
   ```powershell
   # Sprawdź wszystkie usługi związane z wirtualizacją
   Get-Service | Where-Object {$_.DisplayName -like "*Virtual*" -or $_.DisplayName -like "*Hyper*"}
   ```
   
   5. **Alternatywnie, zrestartuj WSL używając wbudowanych poleceń:**
   ```powershell
   wsl --shutdown
   ```
   Poczekaj 20 sekund, a następnie spróbuj ponownie:
   ```powershell
   wsl -d Ubuntu-22.04
   ```
   
   **Jeśli nadal nie działa, przejdź do Kroku 6 (restart komputera).**

**Krok 4: Jeśli Krok 3 nie pomógł, zrestartuj WSL całkowicie**
   W PowerShell jako Administrator:
   ```powershell
   wsl --shutdown
   ```
   Poczekaj 10-15 sekund, a następnie spróbuj ponownie:
   ```powershell
   wsl
   ```

**Krok 5: Sprawdź, czy funkcja WSL jest włączona w Windows**
   W PowerShell jako Administrator:
   ```powershell
   dism.exe /online /enable-feature /featurename:Microsoft-Windows-Subsystem-Linux /all /norestart
   dism.exe /online /enable-feature /featurename:VirtualMachinePlatform /all /norestart
   ```
   Po wykonaniu tych poleceń **zrestartuj komputer**.

**Krok 6: Jeśli wszystkie powyższe kroki nie pomogły - RESTART KOMPUTERA**
   
   **Błąd 5 często wymaga restartu systemu Windows, aby usługa WSL została poprawnie zainicjalizowana.**
   
   1. Zapisz wszystkie otwarte pliki
   2. Zrestartuj komputer
   3. Po restarcie, spróbuj ponownie otworzyć Ubuntu z Menu Start
   
   **Po restarcie, jeśli nadal nie działa, wykonaj Krok 3 ponownie (restart usługi LxssManager).**

**Krok 6: Jeśli nadal nie działa - alternatywne rozwiązanie**
   Jeśli WSL nadal nie działa, możesz spróbować:
   - **Zainstalować Ubuntu ponownie** z Microsoft Store
   - **Użyć Windows Terminal** zamiast standardowego PowerShell (pobierz z Microsoft Store)
   - **Sprawdź, czy masz najnowszą wersję WSL2**: `wsl --update`

**Krok 7: Ostateczne rozwiązanie - użyj Opcji A (OTWIERZ UBUNTU BEZPOŚREDNIO)**
   
   **⚠️ WAŻNE:** Jeśli `wsl` z PowerShell pokazuje błąd 5, **możesz pominąć wszystkie powyższe kroki** i po prostu otworzyć terminal Ubuntu bezpośrednio z Menu Start:
   
   1. Naciśnij klawisz **Windows**
   2. Wpisz **"Ubuntu"** lub **"Ubuntu 22.04"**
   3. Kliknij aplikację **Ubuntu** w wynikach wyszukiwania
   4. Terminal Ubuntu otworzy się w osobnym oknie (zewnętrzna konsola)
   
   **To często działa nawet gdy `wsl` z PowerShell nie działa!** Otwarcie aplikacji Ubuntu bezpośrednio z Menu Start omija problemy z usługą WSL w PowerShell.
   
   Po otwarciu terminala Ubuntu, możesz od razu wykonać polecenia budowania projektu.

**Po zakończeniu kompilacji:**
1. Przejdź do folderu projektu w Eksploratorze Plików Windows:
   `C:\Users\karol\Documents\0 Repozytoria GitHub\10xcards_Game\build_anbernic`
2. Skopiuj plik wykonywalny `10xcards_anbernic` oraz cały folder `data` na kartę SD swojej konsoli.

## Rozwiązywanie Problemów z Kompilacją w Cursor/VS Code

### Problem 1: Polecenia CMake się zawieszają w Cursor

**Przyczyna:** Cursor/VS Code próbuje uruchomić CMake w środowisku Windows zamiast w WSL. Kompilacja ARM wymaga kompilatora `arm-linux-gnueabihf-g++`, który jest dostępny tylko w WSL.

### Problem 2: Błąd WSL - Kod błędu 74 (Wsl/Service/CreateInstance/E_FAIL)

**Objawy:** 
- Terminal Ubuntu nie uruchamia się (nawet jako administrator)
- Komunikat: "Nie można uruchomić dystrybucji. Kod błędu: 74, krok niepowodzenia: 2"
- Komunikat: "Kod błędu: Wsl/Service/CreateInstance/E_FAIL"

**Rozwiązanie krok po kroku:**

**Krok 1: Zrestartuj usługę WSL (wymaga uprawnień administratora)**

1. Otwórz **PowerShell jako Administrator** (kliknij prawym przyciskiem myszy na Start → Windows PowerShell (Administrator))
2. Wykonaj następujące polecenia:
   ```powershell
   # Zatrzymaj wszystkie dystrybucje WSL
   wsl --shutdown
   ```
   Poczekaj 15-20 sekund.

3. Sprawdź i zrestartuj usługę WSL:
   ```powershell
   # Sprawdź status usługi
   Get-Service | Where-Object {$_.Name -like "*wsl*" -or $_.DisplayName -like "*Linux*"}
   
   # Zrestartuj usługę WSL (nazwa może być WSLService lub LxssManager)
   Restart-Service WSLService
   ```
   
   **Uwaga:** Jeśli usługa ma inną nazwę (np. `LxssManager`), użyj tej nazwy zamiast `WSLService`. 
   Sprawdź nazwę w wynikach poprzedniego polecenia `Get-Service`.

4. Poczekaj 10 sekund i spróbuj ponownie:
   ```powershell
   wsl -d Ubuntu-22.04
   ```

**Krok 2: Sprawdź i zaktualizuj WSL**

Przed restartem komputera, spróbuj zaktualizować WSL:

```powershell
# Sprawdź wersję WSL
wsl --version

# Zaktualizuj WSL do najnowszej wersji
wsl --update

# Sprawdź status
wsl --status
```

**Krok 3: Jeśli Krok 1 i 2 nie pomogły - Zrestartuj komputer**

Błąd 74 często wymaga restartu systemu Windows, aby usługa WSL została poprawnie zainicjalizowana:

1. Zapisz wszystkie otwarte pliki
2. Zrestartuj komputer
3. Po restarcie, spróbuj ponownie otworzyć Ubuntu z Menu Start lub użyj Windows Terminal

**Krok 3: Alternatywne rozwiązanie - Użyj Windows Terminal**

Jeśli standardowy terminal Ubuntu nie działa:

1. Zainstaluj **Windows Terminal** z Microsoft Store (jeśli nie masz)
2. Otwórz Windows Terminal
3. Kliknij strzałkę w dół obok zakładki → wybierz **"Ubuntu 22.04"** lub **"Ubuntu"**
4. Terminal Ubuntu powinien się uruchomić

**Krok 4: Jeśli nadal nie działa - Sprawdź wersję WSL**

```powershell
wsl --version
wsl --update
```


**Krok 5: Ostateczne rozwiązanie - Reinstalacja Ubuntu**

Jeśli wszystkie powyższe kroki nie pomogły:

1. Otwórz PowerShell jako Administrator
2. Odinstaluj Ubuntu:
   ```powershell
   wsl --unregister Ubuntu-22.04
   ```
3. Zainstaluj ponownie Ubuntu 22.04 z Microsoft Store
4. Po instalacji, uruchom Ubuntu i skonfiguruj użytkownika

**Krok 6: Użyj alternatywnego skryptu**

Uruchom alternatywny skrypt, który próbuje różnych metod:
```powershell
.\build_anbernic_alternative.ps1
```

**Rozwiązania:**

1. **Użyj skryptu PowerShell (ZALECANE):**
   ```powershell
   .\build_anbernic.ps1
   ```

2. **Użyj zadań VS Code/Cursor:**
   - Naciśnij **Ctrl+Shift+P**
   - Wybierz **"Tasks: Run Task"**
   - Wybierz **"Build Anbernic (ARM) via WSL"**

3. **Wyłącz automatyczną konfigurację CMake w Cursor:**
   - Plik `.vscode/settings.json` został już skonfigurowany z:
     - `"cmake.configureOnOpen": false`
     - `"cmake.configureOnEdit": false`
     - `"cmake.automaticReconfigure": false`
   - To zapobiega zawieszaniu się podczas automatycznej konfiguracji

4. **Użyj zewnętrznego terminala Ubuntu:**
   - Otwórz terminal Ubuntu bezpośrednio z Menu Start (patrz Opcja B powyżej)
   - Wykonaj polecenia kompilacji ręcznie

**Uwaga:** Folder `build/` jest używany do kompilacji Windows (testowej), a `build_anbernic/` do kompilacji ARM (docelowej). Cursor może próbować używać `build/`, co powoduje problemy. Upewnij się, że używasz `build_anbernic/` dla kompilacji ARM.

## Technologia

- **Język:** C++17
- **Grafika i Wejście:** SDL2, SDL2_ttf
- **Parsowanie JSON:** nlohmann/json
- **System Budowania:** CMake
