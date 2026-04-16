Projekt: AI Generator Ofert Sprzedazy
Autor: Mikołaj Szuman

CEL PROJEKTU:
Aplikacja umozliwia generowanie profesjonalnych opisow przedmiotow na aukcje przy uzyciu lokalnego modelu jezykowego. [cite: 3, 4]

INSTRUKCJA URUCHOMIENIA: [cite: 41]
1. Zainstaluj i uruchom program Ollama (https://ollama.com/). [cite: 13]
2. Pobierz model komenda: ollama pull llama3.2:1b [cite: 16]
3. Skompiluj projekt uzywajac komendy:
   g++ main.cpp -o app.exe -lws2_32 -I C:\msys64\ucrt64\include\qt6 -I C:\msys64\ucrt64\include\qt6\QtWidgets -I C:\msys64\ucrt64\include\qt6\QtGui -I C:\msys64\ucrt64\include\qt6\QtCore -L C:\msys64\ucrt64\lib -lQt6Widgets -lQt6Gui -lQt6Core
4. Uruchom plik app.exe. [cite: 44]