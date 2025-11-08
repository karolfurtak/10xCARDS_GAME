# Dokument Wymagań Produktu (PRD): 10xcards Anbernic

## 1. Wprowadzenie i Cel Produktu

**10xcards Anbernic** to aplikacja edukacyjna typu "fiszki" (flashcards) przeznaczona na przenośne konsole do gier, takie jak urządzenia firmy Anbernic. Głównym celem produktu jest umożliwienie użytkownikom nauki i utrwalania wiedzy w engage'ujący sposób, wykorzystując format testu jednokrotnego wyboru. Aplikacja ma być prosta, szybka i w pełni funkcjonalna w trybie offline, co czyni ją idealnym narzędziem do nauki w podróży.

## 2. Grupa Docelowa

Produkt jest skierowany do:
- Uczniów i studentów chcących uczyć się w przerwach, np. w drodze do szkoły.
- Entuzjastów technologii i posiadaczy konsol przenośnych, którzy chcą wykorzystać swoje urządzenia do celów edukacyjnych.
- Osób uczących się języków obcych, terminologii technicznej lub dowolnego innego zagadnienia, które można przedstawić w formie pytań i odpowiedzi.

## 3. Główne Funkcje i Wymagania

### 3.1. System Talii Kart
- **Wymaganie:** Aplikacja musi wczytywać talie kart z zewnętrznego pliku w formacie JSON.
- **Opis:** Umożliwia to użytkownikom łatwe tworzenie i modyfikowanie własnych zestawów do nauki bez potrzeby kompilowania aplikacji na nowo. Format JSON jest czytelny i łatwy do edycji.

### 3.2. Interfejs Użytkownika i Rozgrywka
- **Wymaganie:** Interfejs musi być czytelny na małym ekranie konsoli i w pełni obsługiwany za pomocą fizycznych przycisków.
- **Opis:**
    - Na ekranie wyświetlane jest jedno pytanie oraz cztery możliwe odpowiedzi w układzie siatki 2x2.
    - Wewnątrz każdej ramki z odpowiedzią znajduje się wizualna wskazówka (litera Y, X, B lub A), informująca, który przycisk odpowiada danemu wyborowi.
    - Na ekranie stale widoczne są: licznik kart (np. "Karta 5/30") oraz pasek z podpowiedziami sterowania.

### 3.3. Mechanika Odpowiedzi i Informacja Zwrotna
- **Wymaganie:** Użytkownik musi otrzymywać natychmiastową informację zwrotną o poprawności swojego wyboru.
- **Opis:**
    - Naciśnięcie jednego z przycisków (Y, X, B, A) jest równoznaczne z ostatecznym wyborem odpowiedzi.
    - Po dokonaniu wyboru, ramka z poprawną odpowiedzią podświetla się na zielono.
    - Jeśli użytkownik wybrał błędną odpowiedź, jej ramka dodatkowo podświetla się na czerwono.

### 3.4. Randomizacja
- **Wymaganie:** Aplikacja musi zapobiegać uczeniu się na pamięć poprzez losowość.
- **Opis:**
    - **Tasowanie Odpowiedzi:** Przy każdym wyświetleniu karty, kolejność czterech odpowiedzi jest losowo mieszana.
    - **Tasowanie Talii:** Użytkownik ma możliwość w dowolnym momencie przetasować całą talię kart za pomocą przycisku START.

### 3.5. Sterowanie
- **Wymaganie:** Sterowanie musi być intuicyjne i w pełni wykorzystywać standardowy układ przycisków konsoli.
- **Opis:**
    - **Y, X, B, A:** Bezpośredni wybór odpowiedzi.
    - **START:** Tasowanie talii.
    - **MENU:** Wyjście z aplikacji.
    - Po udzieleniu odpowiedzi, dowolny z przycisków (Y, X, B, A) przenosi do następnej karty.

## 4. Wymagania Niefunkcjonalne
- **Platforma:** Aplikacja jest budowana z myślą o urządzeniach Anbernic z systemem opartym na Linuksie (architektura ARM).
- **Wydajność:** Aplikacja musi działać płynnie, być lekka i szybko się uruchamiać.
- **Zależności:** Projekt opiera się na bibliotekach C++, SDL2, SDL2_ttf oraz nlohmann/json.

## 5. Poza Zakresem (Możliwe Rozszerzenia w Przyszłości)
- Implementacja algorytmu powtórek interwałowych (Spaced Repetition).
- Zapisywanie postępów w nauce.
- Możliwość wyboru talii z poziomu menu aplikacji (bez modyfikacji kodu).
- Obsługa innych typów pytań (np. wpisywanie odpowiedzi).
- Statystyki sesji (procent poprawnych odpowiedzi, czas nauki).
