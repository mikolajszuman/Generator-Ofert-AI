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

#define WIN32_LEAN_AND_MEAN
#include "httplib.h"
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

// Logika komunikacji z lokalnym serwerem Ollama (REST API)
string generujOpis(string nazwa, string stan, string cechy) {
    httplib::Client cli("http://localhost:11434");
    
    string prompt = "Napisz profesjonalna oferte sprzedazy: " + nazwa + 
                    ". Stan: " + stan + ". Cechy: " + cechy + ". Jezyk: polski.";

    json body = {
        {"model", "llama3.2:1b"},
        {"system", "Jestes ekspertem od marketingu i sprzedazy internetowej."},
        {"prompt", prompt},
        {"stream", false}
    };

    auto res = cli.Post("/api/generate", body.dump(), "application/json");

    if (res && res->status == 200) {
        json j = json::parse(res->body);
        return j["response"].get<string>();
    }
    return "Blad polaczenia z serwisem Ollama.";
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Konfiguracja glownego okna aplikacji
    QWidget window;
    window.setWindowTitle("Generator Ofert AI");
    window.setMinimumSize(400, 500);

    // Pionowy uklad elementow GUI
    QVBoxLayout *layout = new QVBoxLayout(&window);

    layout->addWidget(new QLabel("Nazwa przedmiotu:"));
    QLineEdit *editNazwa = new QLineEdit();
    layout->addWidget(editNazwa);

    layout->addWidget(new QLabel("Stan przedmiotu:"));
    QLineEdit *editStan = new QLineEdit();
    layout->addWidget(editStan);

    layout->addWidget(new QLabel("Cechy wyrozniajace:"));
    QLineEdit *editCechy = new QLineEdit();
    layout->addWidget(editCechy);

    QPushButton *btnGeneruj = new QPushButton("Generuj opis");
    layout->addWidget(btnGeneruj);

    layout->addWidget(new QLabel("Wygenerowana tresc:"));
    QTextEdit *txtWynik = new QTextEdit();
    txtWynik->setReadOnly(true);
    layout->addWidget(txtWynik);

    // Obsluga zdarzenia klikniecia przycisku (Sygnaly i Sloty)
    QObject::connect(btnGeneruj, &QPushButton::clicked, [&]() {
        string n = editNazwa->text().toStdString();
        string s = editStan->text().toStdString();
        string c = editCechy->text().toStdString();

        if (n.empty() || s.empty()) {
            QMessageBox::warning(&window, "Blad", "Uzupelnij podstawowe dane przedmiotu!");
            return;
        }

        txtWynik->setText("Trwa generowanie opisu przez AI...");
        app.processEvents(); 

        string wynik = generujOpis(n, s, c);
        txtWynik->setText(QString::fromStdString(wynik));
    });

    window.show();
    return app.exec();
}