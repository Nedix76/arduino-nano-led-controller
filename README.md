## O projekcie

<img width="1708" height="470" alt="WhatsApp Image 2026-07-17 at 23 01 11" src="https://github.com/user-attachments/assets/e6e224dc-202a-4582-82fd-c46439fe970b" />
<img width="603" height="291" alt="Zrzut ekranu 2026-07-17 235127" src="https://github.com/user-attachments/assets/905ae0c6-a15b-416b-a1d2-01638062137e" />


Projekt to responsywny kontroler adresowalnego paska LED (WS2812B) stworzony z myślą o platformie **Arduino Nano (ATmega328P)**. Głównym założeniem było stworzenie systemu, który pozwala na płynne wyświetlanie złożonych animacji świetlnych przy jednoczesnej pełnej kontroli nad parametrami pracy w czasie rzeczywistym przez port szeregowy (Serial Monitor).

Wymagało to rygorystycznego podejścia do zarządzania pamięcią oraz czasem procesora z uwagi na ograniczenia sprzętowe układu AVR.

### Główne wyzwania inżynierskie i rozwiązania:
* **Optymalizacja pamięci RAM (Zasada oszczędności):** Tablica obsługująca 150 diod w bibliotece FastLED zużywa znaczną część z dostępnych 2 KB pamięci RAM w Arduino Nano. Aby zapewnić stabilność systemu i zapobiec przepełnieniu pamięci, całe interaktywne menu tekstowe zostało przeniesione do pamięci Flash za pomocą makra `F()`.
* **Nieblokująca architektura (Płynność animacji):** Zamiast tradycyjnej funkcji `delay()`, która zamraża działanie procesora, silnik efektów opiera się na maszynie stanów sterowanej czasem systemowym `millis()`. Dzięki temu mikrokontroler potrafi w tym samym ułamku sekundy renderować animację oraz bez opóźnień przetwarzać nowe komendy wpisywane przez użytkownika w Serial Monitorze.
* **Parser komend tekstowych:** Napisałem autorski, lekki parser, który sprawnie dekoduje wiadomości tekstowe, wycina zbędne znaki i natychmiastowo mapuje przesłane wartości (jasność, prędkość, kolory w formacie HEX) na zmienne sterujące efektami.
