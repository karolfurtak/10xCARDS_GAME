# Stos Technologiczny (Tech Stack): 10xcards Anbernic

Ten dokument opisuje technologie, biblioteki i narzędzia użyte do stworzenia aplikacji `10xcards Anbernic`.

## 1. Język Programowania: C++17

- **Opis:** Głównym językiem projektu jest C++ w standardzie 17.
- **Uzasadnienie:**
    - **Wydajność:** C++ oferuje wysoką wydajność i niskopoziomową kontrolę nad zasobami, co jest kluczowe dla urządzeń o ograniczonej mocy obliczeniowej, takich jak konsole przenośne.
    - **Przenośność:** Kod napisany w C++ jest wysoce przenośny, co umożliwiło kompilację tej samej bazy kodu zarówno na architekturę PC (do testów), jak i docelową architekturę ARM.
    - **Nowoczesne Funkcje:** Standard C++17 dostarcza wielu udogodnień i nowoczesnych konstrukcji językowych, które ułatwiają pisanie czystego i bezpiecznego kodu (np. `std::vector`, `std::string`, inteligentne wskaźniki).

## 2. Biblioteki Graficzne i Wejścia: SDL2

- **Opis:** Simple DirectMedia Layer (SDL) to wieloplatformowa biblioteka deweloperska niskiego poziomu, która zapewnia dostęp do audio, klawiatury, myszy, joysticka i grafiki. W projekcie wykorzystano:
    - **SDL2 (rdzeń):** Do tworzenia okna, renderowania grafiki 2D oraz obsługi zdarzeń wejściowych (klawiatura, joystick).
    - **SDL2_ttf:** Do renderowania tekstu na ekranie z użyciem czcionek TrueType (.ttf).
- **Uzasadnienie:**
    - **Wieloplatformowość:** SDL jest znany ze swojej doskonałej przenośności i działa na praktycznie każdej platformie, w tym na różnych odmianach Linuksa używanych w konsolach Anbernic.
    - **Prostota i Wydajność:** Oferuje prosty, niskopoziomowy dostęp do sprzętu graficznego, co pozwala na tworzenie szybkich i responsywnych aplikacji 2D bez narzutu dużych silników gier.

## 3. Parsowanie Danych: nlohmann/json

- **Opis:** Jest to popularna, "header-only" biblioteka do pracy z formatem JSON w C++.
- **Uzasadnienie:**
    - **Łatwość Użycia:** Umożliwia wczytywanie i parsowanie plików JSON za pomocą intuicyjnej składni, co znacznie uprościło mechanizm ładowania talii kart.
    - **Brak Zależności:** Jako biblioteka "header-only", nie wymagała osobnej kompilacji ani linkowania, co uprościło konfigurację projektu – wystarczyło dołączyć jeden plik nagłówkowy.

## 4. System Budowania: CMake

- **Opis:** CMake to wieloplatformowe narzędzie do automatyzacji procesu kompilacji.
- **Uzasadnienie:**
    - **Elastyczność:** CMake pozwala na definiowanie procesu budowania w sposób niezależny od konkretnego kompilatora czy systemu operacyjnego.
    - **Wsparcie dla Kompilacji Krzyżowej:** Jest to standard w branży, który doskonale wspiera kompilację krzyżową (cross-compilation) poprzez użycie plików `toolchain`, co było kluczowe w naszym procesie deweloperskim.

## 5. Środowisko Kompilacji Krzyżowej

- **Opis:** Aby zbudować aplikację dla architektury ARM na komputerze z systemem Windows, wykorzystano następujące narzędzia:
    - **WSL (Windows Subsystem for Linux):** Umożliwia uruchamianie natywnego środowiska Linuksa bezpośrednio w systemie Windows.
    - **Ubuntu 22.04 LTS:** Wybrana dystrybucja Linuksa, znana ze stabilności i dobrego wsparcia dla pakietów deweloperskich.
    - **Kompilator `g++-arm-linux-gnueabihf`:** Specjalistyczny kompilator krzyżowy, który tłumaczy kod C++ na instrukcje zrozumiałe dla procesorów ARM używanych w konsolach.
- **Uzasadnienie:** Taki zestaw narzędzi stanowi standardowe, stabilne i dobrze udokumentowane środowisko do tworzenia oprogramowania na platformy wbudowane (embedded) z poziomu komputera deweloperskiego.
