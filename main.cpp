#include <winsock2.h>
#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include <QMessageBox>
#include <string>
#include <iostream>

// Biblioteki do obsługi sieci i formatu danych JSON
#define WIN32_LEAN_AND_MEAN
#include "httplib.h"
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

// --- SEKCJA LOGIKI AI ---
// Funkcja komunikuje się z lokalnym serwerem Ollama przez protokół HTTP (REST API)
string generujOpis(string nazwa, string stan, string cechy) {
    httplib::Client cli("http://localhost:11434");
    
    // Przygotowanie treści zapytania (Prompt Engineering)
    string prompt = "Napisz profesjonalna oferte sprzedazy: " + nazwa + 
                    ". Stan: " + stan + ". Cechy: " + cechy + ". Jezyk: polski.";

    // Budowa struktury JSON wymaganej przez model Llama
    json body = {
        {"model", "llama3.2:1b"},
        {"system", "Jestes ekspertem od marketingu i sprzedazy internetowej."},
        {"prompt", prompt},
        {"stream", false}
    };

    // Wysłanie żądania POST i odebranie odpowiedzi
    auto res = cli.Post("/api/generate", body.dump(), "application/json");

    if (res && res->status == 200) {
        json j = json::parse(res->body);
        return j["response"].get<string>(); // Wyciągnięcie samego tekstu odpowiedzi
    }
    return "Blad polaczenia z serwisem Ollama.";
}

// --- SEKCJA INTERFEJSU UŻYTKOWNIKA (GUI) ---
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Główne okno aplikacji
    QWidget window;
    window.setWindowTitle("Generator Ofert AI");
    window.setMinimumSize(400, 500);

    // Layout pionowy - układa elementy jeden pod drugim
    QVBoxLayout *layout = new QVBoxLayout(&window);

    // Formularz wprowadzania danych
    layout->addWidget(new QLabel("Nazwa przedmiotu:"));
    QLineEdit *editNazwa = new QLineEdit();
    layout->addWidget(editNazwa);

    layout->addWidget(new QLabel("Stan przedmiotu:"));
    QLineEdit *editStan = new QLineEdit();
    layout->addWidget(editStan);

    layout->addWidget(new QLabel("Cechy wyrozniajace:"));
    QLineEdit *editCechy = new QLineEdit();
    layout->addWidget(editCechy);

    // Przycisk wyzwalający generowanie
    QPushButton *btnGeneruj = new QPushButton("Generuj opis");
    layout->addWidget(btnGeneruj);

    // Pole tekstowe do wyświetlenia gotowej oferty (tylko do odczytu)
    layout->addWidget(new QLabel("Wygenerowana tresc:"));
    QTextEdit *txtWynik = new QTextEdit();
    txtWynik->setReadOnly(true);
    layout->addWidget(txtWynik);

    // --- OBSŁUGA ZDARZEŃ (Sygnały i Sloty) ---
    QObject::connect(btnGeneruj, &QPushButton::clicked, [&]() {
        // Pobranie tekstu z pól GUI i konwersja na standardowe stringi C++
        string n = editNazwa->text().toStdString();
        string s = editStan->text().toStdString();
        string c = editCechy->text().toStdString();

        // Walidacja - sprawdzenie czy użytkownik wpisał dane
        if (n.empty() || s.empty()) {
            QMessageBox::warning(&window, "Blad", "Uzupelnij podstawowe dane przedmiotu!");
            return;
        }

        // Informacja dla użytkownika przed rozpoczęciem pracy przez AI
        txtWynik->setText("Trwa generowanie opisu przez AI...");
        app.processEvents(); // Odświeżenie okna, aby pokazać powyższy komunikat

        // Wywołanie logiki AI i wyświetlenie wyniku w oknie
        string wynik = generujOpis(n, s, c);
        txtWynik->setText(QString::fromStdString(wynik));
    });

    window.show();
    return app.exec(); // Uruchomienie pętli zdarzeń aplikacji
}