#include <iostream>

#include "BL/Tools/Manager/Menu.h"

#include "PrioQueue.h"

namespace Messerli::Tools::Manager::UI {
void ShowMenu()
{
    std::cout << "\n==============================";
    std::cout << "\n    Patienten-Warteschlange   ";
    std::cout << "\n==============================";
    std::cout << "\n1. Neuen Patienten hinzufügen";
    std::cout << "\n2. Neuen Notfallpatienten (mit Anamnese) hinzufügen";
    std::cout << "\n3. Patienten mit höchster Priorität behandeln";
    std::cout << "\n4. Alle Patienten anzeigen";
    std::cout << "\n5. Alle Patienten löschen";
    std::cout << "\n6. Programm beenden";
    std::cout << "\n==============================\n";
    std::cout << "Auswahl: ";
}

int Menu()
{
    Types::PrioQueue queue;
    queue . Insert(15, "Peter Parker");
    queue . Insert(25, "Tony Stark");
    queue . Insert(4, "Bruce Banner");

    queue . Insert(100, "Bruce Wayne", "Hart auf die Fresse bekommen");
    queue . Insert(105, "Der Joker", "Hat noch mehr auf die Fresse bekommen");
    queue . Insert(5, "Lex Luthor", "Kopfschmerzen");
    queue . Insert(50, "Clark Kent", "Grippe");
    queue . Insert(75, "Diana Prince", "Verstauchung am linken Fuss");
    queue . Insert(90, "Thor Odinson", "Sturz aus grosser Höhe");
    queue . Insert(75, "Natasha Romanoff", "Schusswunde am rechten Arm");
    queue . Insert(200, "Steve Rogers", "Mehrere Schusswunden und Knochenbrüche");
    queue . Insert(150, "Wanda Maximoff", "Verbrennungen am ganzen Körper");
    queue . Insert(150, " Loki Laufeyson ", " Stichwunde am Bauch ");

    auto running = true;
    while (running) {
        ShowMenu();

        int choice;
        std::cin >> choice;

        switch (choice) {
            case 1:
            {
                std::string name;
                unsigned int prio;
                std::cout << "\nName: ";
                std::cin . ignore();
                std::getline(std::cin, name);
                std::cout << "Priorität (Zahl): ";
                std::cin >> prio;

                if (queue . Insert(prio, name))
                    std::cout << "Patient erfolgreich hinzugefügt.\n";
                else
                    std::cout << "Fehler: Diese Priorität ist bereits vergeben!\n";

                break;
            }

            case 2:
            {
                std::string name, anam;
                unsigned int prio;
                std::cout << "\nName: ";
                std::cin . ignore();
                std::getline(std::cin, name);
                std::cout << "Priorität (Zahl): ";
                std::cin >> prio;
                std::cin . ignore();
                std::cout << "Anamnese: ";
                std::getline(std::cin, anam);

                if (queue . Insert(prio, name, anam))
                    std::cout << "Notfallpatient erfolgreich hinzugefügt.\n";
                else
                    std::cout << "Fehler: Diese Priorität ist bereits vergeben!\n";

                break;
            }

            case 3:
            {
                std::string treated;
                queue . DeleteMax(treated);
                if (!treated . empty())
                    std::cout << "\nBehandelter Patient: " << treated << "\n";
                else
                    std::cout << "\nKeine Patienten in der Warteschlange!\n";
                break;
            }

            case 4:
            {
                std::cout << "\nAktuelle Warteschlange:\n";
                queue . Display();
                break;
            }

            case 5:
            {
                queue . DeleteAll();
                std::cout << "\nAlle Patienten wurden gelöscht.\n";
                break;
            }

            case 6:
            {
                std::cout << "\nProgramm beendet.\n";
                std::string (treated);
                queue . DeleteMax(treated);

                running = false;
                break;
            }

            default: std::cout << "Ungültige Auswahl.\n";
                break;
        }
    }

    return 0;
}
}