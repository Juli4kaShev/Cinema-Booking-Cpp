#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

const int ROWS = 5;
const int SEATS = 8;
int hall[ROWS][SEATS] = {0};

struct Movie {
    string name;
    double price;
    string time;
    Movie(string n, double p, string t) : name(n), price(p), time(t) {}
};

void clearScreen() {
    system("cls");
}

void printHeader() {
    cout << "#############################################" << endl;
    cout << "#           CINEMA BOOKING SYSTEM           #" << endl;
    cout << "#############################################" << endl;
    cout << endl;
}

void saveTicketToFile(string movieName, int r, int s, double price) {
    ofstream file;
    file.open("ticket_receipt.txt", ios::app);
    
    if (file.is_open()) {
        file << "-----------------------------" << endl;
        file << "       КВИТОК У КІНО        " << endl;
        file << "-----------------------------" << endl;
        file << "Фільм: " << movieName << endl;
        file << "Час сеансу: Сьогодні" << endl;
        file << "Місце: Ряд " << r + 1 << ", Місце " << s + 1 << endl;
        file << "До сплати: " << price << " грн" << endl;
        file << "-----------------------------" << endl;
        file << endl;
        file.close();
    }
}

void showHall() {
    cout << "\n\t[     Е К Р А Н     ]\n\n";
    
    for (int i = 0; i < ROWS; i++) {
        cout << "Ряд " << i + 1 << "\t";
        for (int j = 0; j < SEATS; j++) {
            if (hall[i][j] == 0) {
                cout << "[O] ";
            } else {
                cout << "[X] ";
            }
        }
        cout << endl;
    }
    cout << "\n[O] - Вільно  [X] - Зайнято" << endl;
    cout << "---------------------------------------------" << endl;
}

void showMovies(vector<Movie>& movies) {
    cout << "Доступні фільми на сьогодні:" << endl;
    cout << "---------------------------------------------" << endl;
    for (int i = 0; i < movies.size(); i++) {
        cout << i + 1 << ". " << movies[i].name;
        cout << " | Час: " << movies[i].time;
        cout << " | Ціна: " << movies[i].price << " грн" << endl;
    }
    cout << "---------------------------------------------" << endl;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");

    vector<Movie> cinema;
    cinema.push_back(Movie("Аватар: Шлях води", 150.0, "18:00"));
    cinema.push_back(Movie("Дюна: Частина друга", 140.0, "20:30"));
    cinema.push_back(Movie("Вартові Галактики 3", 130.0, "15:45"));
    cinema.push_back(Movie("Оппенгеймер", 160.0, "19:00"));

    int option = 0;
    int selectedMovie = -1;
    double totalProfit = 0.0;

    while (option != 4) {
        clearScreen();
        printHeader();
        
        cout << "ГОЛОВНЕ МЕНЮ:" << endl;
        cout << "1. Переглянути афішу" << endl;
        cout << "2. Забронювати квиток" << endl;
        cout << "3. Переглянути статистику (Адмін)" << endl;
        cout << "4. Вихід" << endl;
        cout << "\nВаш вибір > ";
        cin >> option;

        if (option == 1) {
            clearScreen();
            printHeader();
            showMovies(cinema);
            cout << "\nНатисніть будь-яку клавішу та Enter для повернення...";
            string temp;
            cin >> temp;
        }
        else if (option == 2) {
            clearScreen();
            printHeader();
            showMovies(cinema);

            cout << "\nВведіть номер фільму (1-4): ";
            cin >> selectedMovie;

            if (selectedMovie < 1 || selectedMovie > cinema.size()) {
                cout << "Помилка! Такого фільму немає." << endl;
                cout << "Натисніть Enter...";
                cin.ignore(); cin.get();
                continue;
            }

            int movieIndex = selectedMovie - 1;
            
            showHall();

            int r, s;
            cout << "Оберіть ряд (1-" << ROWS << "): ";
            cin >> r;
            cout << "Оберіть місце (1-" << SEATS << "): ";
            cin >> s;

            r--; 
            s--; 

            if (r < 0 || r >= ROWS || s < 0 || s >= SEATS) {
                cout << "\nПОМИЛКА: Невірні координати місця!" << endl;
            } 
            else if (hall[r][s] == 1) {
                cout << "\nПОМИЛКА: Це місце вже зайняте!" << endl;
            } 
            else {
                hall[r][s] = 1;
                totalProfit += cinema[movieIndex].price;
                
                cout << "\nУСПІШНО! Місце заброньовано." << endl;
                cout << "Фільм: " << cinema[movieIndex].name << endl;
                cout << "До сплати: " << cinema[movieIndex].price << " грн" << endl;
                
                saveTicketToFile(cinema[movieIndex].name, r, s, cinema[movieIndex].price);
                cout << "Електронний чек збережено у файл." << endl;
            }

            cout << "\nНатисніть будь-яку клавішу та Enter для продовження...";
            string dummy;
            cin >> dummy;
        }
        else if (option == 3) {
            clearScreen();
            printHeader();
            int soldCount = 0;
            
            for(int i = 0; i < ROWS; i++) {
                for(int j = 0; j < SEATS; j++) {
                    if(hall[i][j] == 1) {
                        soldCount++;
                    }
                }
            }

            cout << "СТАТИСТИКА ПРОДАЖІВ" << endl;
            cout << "-------------------------" << endl;
            cout << "Продано квитків: " << soldCount << endl;
            cout << "Вільних місць: " << (ROWS * SEATS) - soldCount << endl;
            cout << "Загальна виручка: " << totalProfit << " грн" << endl;
            cout << "-------------------------" << endl;
            
            cout << "\nНатисніть будь-яку клавішу та Enter...";
            string dummy;
            cin >> dummy;
        }
        else if (option == 4) {
            cout << "\nДякуємо, що обрали наш кінотеатр!" << endl;
        }
        else {
            cout << "Невідома команда." << endl;
        }
    }

    return 0;
}