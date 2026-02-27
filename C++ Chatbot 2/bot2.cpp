// ============================================================================
//  C++ Chat Bot v3.0 — Modern Console Assistant
//  Original concept by Yunus E. V. | Modernized & expanded edition
// ============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <random>
#include <chrono>
#include <thread>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cctype>
#include <limits>
#include <numeric>

using namespace std;

// ─────────────────────────────────────────────────────────────────────────────
//  ANSI Color Utilities
// ─────────────────────────────────────────────────────────────────────────────

namespace Color {
    const string RESET   = "\033[0m";
    const string BOLD    = "\033[1m";
    const string DIM     = "\033[2m";
    const string ITALIC  = "\033[3m";
    const string ULINE   = "\033[4m";

    const string BLACK   = "\033[30m";
    const string RED     = "\033[31m";
    const string GREEN   = "\033[32m";
    const string YELLOW  = "\033[33m";
    const string BLUE    = "\033[34m";
    const string MAGENTA = "\033[35m";
    const string CYAN    = "\033[36m";
    const string WHITE   = "\033[37m";

    const string BG_BLACK   = "\033[40m";
    const string BG_RED     = "\033[41m";
    const string BG_GREEN   = "\033[42m";
    const string BG_YELLOW  = "\033[43m";
    const string BG_BLUE    = "\033[44m";
    const string BG_MAGENTA = "\033[45m";
    const string BG_CYAN    = "\033[46m";
    const string BG_WHITE   = "\033[47m";

    const string BRIGHT_CYAN    = "\033[96m";
    const string BRIGHT_GREEN   = "\033[92m";
    const string BRIGHT_YELLOW  = "\033[93m";
    const string BRIGHT_RED     = "\033[91m";
    const string BRIGHT_MAGENTA = "\033[95m";
    const string BRIGHT_WHITE   = "\033[97m";
}

// ─────────────────────────────────────────────────────────────────────────────
//  Random Engine (modern C++ <random>)
// ─────────────────────────────────────────────────────────────────────────────

static mt19937& rng() {
    static mt19937 engine(static_cast<unsigned>(
        chrono::steady_clock::now().time_since_epoch().count()));
    return engine;
}

int randomInt(int lo, int hi) {
    uniform_int_distribution<int> dist(lo, hi);
    return dist(rng());
}

// ─────────────────────────────────────────────────────────────────────────────
//  TUI Drawing Helpers
// ─────────────────────────────────────────────────────────────────────────────

void typeEffect(const string& text, int delayMs = 18) {
    for (char c : text) {
        cout << c << flush;
        this_thread::sleep_for(chrono::milliseconds(delayMs));
    }
}

void printSeparator(int width = 60) {
    cout << Color::DIM << Color::CYAN;
    for (int i = 0; i < width; ++i) cout << "\u2500";
    cout << Color::RESET << "\n";
}

void printDoubleSeparator(int width = 60) {
    cout << Color::BOLD << Color::CYAN;
    for (int i = 0; i < width; ++i) cout << "\u2550";
    cout << Color::RESET << "\n";
}

void printBoxTop(int width = 60) {
    cout << Color::CYAN << "\u2554";
    for (int i = 0; i < width - 2; ++i) cout << "\u2550";
    cout << "\u2557" << Color::RESET << "\n";
}

void printBoxBottom(int width = 60) {
    cout << Color::CYAN << "\u255A";
    for (int i = 0; i < width - 2; ++i) cout << "\u2550";
    cout << "\u255D" << Color::RESET << "\n";
}

void printBoxLine(const string& text, int width = 60) {
    // Calculate visible length (strip ANSI codes for padding)
    string stripped;
    bool inEsc = false;
    for (char c : text) {
        if (c == '\033') inEsc = true;
        else if (inEsc && isalpha(c)) inEsc = false;
        else if (!inEsc) stripped += c;
    }
    int visLen = static_cast<int>(stripped.size());
    int padding = max(0, width - 4 - visLen);

    cout << Color::CYAN << "\u2551 " << Color::RESET
         << text;
    for (int i = 0; i < padding; ++i) cout << " ";
    cout << Color::CYAN << " \u2551" << Color::RESET << "\n";
}

void printBoxEmpty(int width = 60) {
    printBoxLine("", width);
}

void botSay(const string& msg) {
    cout << Color::BRIGHT_CYAN << Color::BOLD << "  Bot > " << Color::RESET;
    typeEffect(msg, 12);
    cout << "\n";
}

void botPrint(const string& msg) {
    cout << Color::BRIGHT_CYAN << Color::BOLD << "  Bot > " << Color::RESET
         << msg << "\n";
}

void successMsg(const string& msg) {
    cout << Color::BRIGHT_GREEN << "  [OK] " << Color::RESET << msg << "\n";
}

void errorMsg(const string& msg) {
    cout << Color::BRIGHT_RED << "  [!]  " << Color::RESET << msg << "\n";
}

void promptMsg(const string& msg) {
    cout << Color::BRIGHT_YELLOW << "  >>> " << Color::RESET << msg;
}

string getUserInput(const string& prompt = "") {
    if (!prompt.empty()) promptMsg(prompt);
    string input;
    getline(cin, input);
    return input;
}

double getUserDouble(const string& prompt) {
    while (true) {
        promptMsg(prompt);
        string line;
        getline(cin, line);
        try {
            size_t pos;
            double val = stod(line, &pos);
            if (pos == line.size()) return val;
        } catch (...) {}
        errorMsg("Please enter a valid number.");
    }
}

int getUserInt(const string& prompt) {
    while (true) {
        promptMsg(prompt);
        string line;
        getline(cin, line);
        try {
            size_t pos;
            int val = stoi(line, &pos);
            if (pos == line.size()) return val;
        } catch (...) {}
        errorMsg("Please enter a valid integer.");
    }
}

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return tolower(c); });
    return s;
}

void pressEnterToContinue() {
    cout << "\n" << Color::DIM << "  Press Enter to return to menu..."
         << Color::RESET;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    // If the buffer was already clear, the above may consume the newline.
    // We just need one pause.
}

// ─────────────────────────────────────────────────────────────────────────────
//  Data
// ─────────────────────────────────────────────────────────────────────────────

const vector<string> usPresidents = {
    "George Washington",       "John Adams",
    "Thomas Jefferson",        "James Madison",
    "James Monroe",            "John Quincy Adams",
    "Andrew Jackson",          "Martin Van Buren",
    "William Henry Harrison",  "John Tyler",
    "James K. Polk",           "Zachary Taylor",
    "Millard Fillmore",        "Franklin Pierce",
    "James Buchanan",          "Abraham Lincoln",
    "Andrew Johnson",          "Ulysses S. Grant",
    "Rutherford B. Hayes",     "James Garfield",
    "Chester Arthur",          "Grover Cleveland",
    "Benjamin Harrison",       "Grover Cleveland",
    "William McKinley",        "Theodore Roosevelt",
    "William Howard Taft",     "Woodrow Wilson",
    "Warren G. Harding",       "Calvin Coolidge",
    "Herbert Hoover",          "Franklin D. Roosevelt",
    "Harry S. Truman",         "Dwight Eisenhower",
    "John F. Kennedy",         "Lyndon B. Johnson",
    "Richard Nixon",           "Gerald Ford",
    "Jimmy Carter",            "Ronald Reagan",
    "George H. W. Bush",       "Bill Clinton",
    "George W. Bush",          "Barack Obama",
    "Donald Trump",            "Joe Biden"
};

const vector<string> turkishPresidents = {
    "Mustafa Kemal Ataturk",   "Ismet Inonu",
    "Celal Bayar",             "Cemal Gursel",
    "Cevdet Sunay",            "Fahri Koruturk",
    "Kenan Evren",             "Turgut Ozal",
    "Suleyman Demirel",        "Ahmet Necdet Sezer",
    "Abdullah Gul",            "Recep Tayyip Erdogan"
};

const vector<string> penguinSpecies = {
    "Emperor Penguin",         "King Penguin",
    "Gentoo Penguin",          "Magellanic Penguin",
    "Chinstrap Penguin",       "Adelie Penguin",
    "Macaroni Penguin",        "Rockhopper Penguin",
    "Little Blue Penguin",     "African Penguin",
    "Galapagos Penguin",       "Humboldt Penguin",
    "Yellow-eyed Penguin",     "Fiordland Penguin",
    "Snares Penguin",          "Royal Penguin",
    "Erect-crested Penguin",   "Northern Rockhopper Penguin"
};

const vector<string> quotes = {
    "'Be yourself; everyone else is already taken.' — Oscar Wilde",
    "'You only live once, but if you do it right, once is enough.' — Mae West",
    "'If you tell the truth, you don't have to remember anything.' — Mark Twain",
    "'A friend is someone who knows all about you and still loves you.' — Elbert Hubbard",
    "'To live is the rarest thing in the world. Most people exist, that is all.' — Oscar Wilde",
    "'In the middle of difficulty lies opportunity.' — Albert Einstein",
    "'The only way to do great work is to love what you do.' — Steve Jobs",
    "'Life is what happens when you're busy making other plans.' — John Lennon",
    "'The future belongs to those who believe in the beauty of their dreams.' — Eleanor Roosevelt",
    "'It does not matter how slowly you go as long as you do not stop.' — Confucius",
    "'Strive not to be a success, but rather to be of value.' — Albert Einstein",
    "'The mind is everything. What you think you become.' — Buddha",
    "'An unexamined life is not worth living.' — Socrates",
    "'Turn your wounds into wisdom.' — Oprah Winfrey",
    "'The best time to plant a tree was 20 years ago. The second best time is now.' — Chinese Proverb",
    "'Everything you've ever wanted is on the other side of fear.' — George Addair"
};

const vector<string> funFacts = {
    "Honey never spoils. Archaeologists have found 3000-year-old honey that was still edible.",
    "Octopuses have three hearts and blue blood.",
    "A group of flamingos is called a 'flamboyance'.",
    "Bananas are berries, but strawberries aren't.",
    "The shortest war in history lasted 38 to 45 minutes (Britain vs Zanzibar, 1896).",
    "Venus is the only planet that spins clockwise.",
    "A day on Venus is longer than a year on Venus.",
    "There are more possible iterations of a game of chess than atoms in the observable universe.",
    "The inventor of the Pringles can is buried in one.",
    "Cows have best friends and get stressed when separated.",
    "The total weight of all ants on Earth is roughly equal to the total weight of all humans.",
    "Scotland's national animal is the unicorn."
};

// In-memory to-do list
static vector<string> todoList;

// ─────────────────────────────────────────────────────────────────────────────
//  Feature Implementations
// ─────────────────────────────────────────────────────────────────────────────

// 1. Calculator
void featureCalculator() {
    cout << "\n";
    printSeparator();
    botSay("Welcome to the Calculator!");
    cout << "\n";
    cout << Color::BRIGHT_WHITE
         << "  Operations:  " << Color::YELLOW << "+"
         << Color::RESET << " Add   "
         << Color::YELLOW << "-" << Color::RESET << " Subtract   "
         << Color::YELLOW << "*" << Color::RESET << " Multiply   "
         << Color::YELLOW << "/" << Color::RESET << " Divide\n"
         << "               "
         << Color::YELLOW << "^" << Color::RESET << " Power   "
         << Color::YELLOW << "%" << Color::RESET << " Modulo   "
         << Color::YELLOW << "sqrt" << Color::RESET << "   "
         << Color::YELLOW << "cbrt" << Color::RESET << "\n\n";

    string op = getUserInput("Enter operation (+, -, *, /, ^, %, sqrt, cbrt): ");
    op = toLower(op);

    if (op == "sqrt") {
        double a = getUserDouble("Enter number: ");
        if (a < 0) { errorMsg("Cannot take square root of a negative number."); return; }
        successMsg("sqrt(" + to_string(a) + ") = " + to_string(sqrt(a)));
    } else if (op == "cbrt") {
        double a = getUserDouble("Enter number: ");
        successMsg("cbrt(" + to_string(a) + ") = " + to_string(cbrt(a)));
    } else {
        double a = getUserDouble("Enter first number: ");
        double b = getUserDouble("Enter second number: ");
        double result = 0;
        string opSymbol = op;

        if (op == "+")      result = a + b;
        else if (op == "-") result = a - b;
        else if (op == "*") result = a * b;
        else if (op == "/") {
            if (b == 0) { errorMsg("Division by zero is undefined."); return; }
            result = a / b;
        }
        else if (op == "^") result = pow(a, b);
        else if (op == "%") {
            if (b == 0) { errorMsg("Modulo by zero is undefined."); return; }
            result = fmod(a, b);
        }
        else { errorMsg("Unknown operation: " + op); return; }

        cout << "\n";
        successMsg(to_string(a) + " " + opSymbol + " " + to_string(b) +
                   " = " + Color::BOLD + Color::BRIGHT_GREEN + to_string(result) + Color::RESET);
    }
}

// 2. Unit Converter
void featureUnitConverter() {
    cout << "\n";
    printSeparator();
    botSay("Unit Converter at your service!");
    cout << "\n";
    cout << Color::BRIGHT_WHITE
         << "  Categories:\n"
         << Color::YELLOW << "    1" << Color::RESET << "  Temperature  (Celsius / Fahrenheit / Kelvin)\n"
         << Color::YELLOW << "    2" << Color::RESET << "  Length       (Meters / Feet / Km / Miles)\n"
         << Color::YELLOW << "    3" << Color::RESET << "  Weight       (Kg / Pounds / Ounces)\n\n";

    int cat = getUserInt("Choose category (1-3): ");

    if (cat == 1) {
        cout << Color::DIM << "    c2f  c2k  f2c  f2k  k2c  k2f\n" << Color::RESET;
        string conv = toLower(getUserInput("Conversion (e.g. c2f): "));
        double val = getUserDouble("Value: ");
        double res = 0;
        string unit;

        if      (conv == "c2f") { res = val * 9.0/5.0 + 32;    unit = "F"; }
        else if (conv == "c2k") { res = val + 273.15;           unit = "K"; }
        else if (conv == "f2c") { res = (val - 32) * 5.0/9.0;  unit = "C"; }
        else if (conv == "f2k") { res = (val - 32) * 5.0/9.0 + 273.15; unit = "K"; }
        else if (conv == "k2c") { res = val - 273.15;           unit = "C"; }
        else if (conv == "k2f") { res = (val - 273.15) * 9.0/5.0 + 32; unit = "F"; }
        else { errorMsg("Unknown conversion."); return; }

        successMsg(to_string(val) + " -> " + Color::BOLD + to_string(res) + " " + unit + Color::RESET);

    } else if (cat == 2) {
        cout << Color::DIM << "    m2ft  ft2m  km2mi  mi2km\n" << Color::RESET;
        string conv = toLower(getUserInput("Conversion (e.g. m2ft): "));
        double val = getUserDouble("Value: ");
        double res = 0;
        string unit;

        if      (conv == "m2ft")  { res = val * 3.28084;  unit = "ft"; }
        else if (conv == "ft2m")  { res = val / 3.28084;  unit = "m"; }
        else if (conv == "km2mi") { res = val * 0.621371; unit = "mi"; }
        else if (conv == "mi2km") { res = val / 0.621371; unit = "km"; }
        else { errorMsg("Unknown conversion."); return; }

        successMsg(to_string(val) + " -> " + Color::BOLD + to_string(res) + " " + unit + Color::RESET);

    } else if (cat == 3) {
        cout << Color::DIM << "    kg2lb  lb2kg  kg2oz  oz2kg\n" << Color::RESET;
        string conv = toLower(getUserInput("Conversion (e.g. kg2lb): "));
        double val = getUserDouble("Value: ");
        double res = 0;
        string unit;

        if      (conv == "kg2lb") { res = val * 2.20462; unit = "lb"; }
        else if (conv == "lb2kg") { res = val / 2.20462; unit = "kg"; }
        else if (conv == "kg2oz") { res = val * 35.274;  unit = "oz"; }
        else if (conv == "oz2kg") { res = val / 35.274;  unit = "kg"; }
        else { errorMsg("Unknown conversion."); return; }

        successMsg(to_string(val) + " -> " + Color::BOLD + to_string(res) + " " + unit + Color::RESET);
    } else {
        errorMsg("Invalid category.");
    }
}

// 3. Presidents List
void featurePresidents() {
    cout << "\n";
    printSeparator();
    botSay("Here are the presidents!");
    cout << "\n";

    cout << Color::BOLD << Color::BRIGHT_YELLOW
         << "  United States Presidents\n" << Color::RESET;
    printSeparator(40);
    for (size_t i = 0; i < usPresidents.size(); ++i) {
        cout << Color::DIM << "  " << setw(3) << right << (i + 1) << ". "
             << Color::RESET << Color::WHITE << usPresidents[i] << "\n";
    }

    cout << "\n";
    cout << Color::BOLD << Color::BRIGHT_YELLOW
         << "  Turkish Presidents\n" << Color::RESET;
    printSeparator(40);
    for (size_t i = 0; i < turkishPresidents.size(); ++i) {
        cout << Color::DIM << "  " << setw(3) << right << (i + 1) << ". "
             << Color::RESET << Color::WHITE << turkishPresidents[i] << "\n";
    }
}

// 4. Penguin Species
void featurePenguins() {
    cout << "\n";
    printSeparator();
    botSay("Here are the penguin species!");
    cout << "\n";

    for (size_t i = 0; i < penguinSpecies.size(); ++i) {
        cout << Color::BRIGHT_CYAN << "  " << setw(3) << right << (i + 1) << ". "
             << Color::RESET << Color::WHITE << penguinSpecies[i] << "\n";
    }
}

// 5. Random Quote
void featureQuote() {
    cout << "\n";
    printSeparator();
    int idx = randomInt(0, static_cast<int>(quotes.size()) - 1);
    cout << "\n";
    cout << Color::ITALIC << Color::BRIGHT_MAGENTA
         << "    " << quotes[idx]
         << Color::RESET << "\n\n";
}

// 6. Clean Your Room
void featureCleanRoom() {
    cout << "\n";
    printSeparator();
    botSay("Alright, here's your reminder...");
    cout << "\n";
    for (int i = 0; i < 5; ++i) {
        this_thread::sleep_for(chrono::milliseconds(300));
        cout << Color::BOLD << Color::BRIGHT_RED
             << "    " << (i + 1) << ". CLEAN YOUR ROOM! "
             << Color::RESET << "\n";
    }
    cout << "\n";
    botPrint("There. No excuses now!");
}

// 7. Number Guessing Game
void featureGuessGame() {
    cout << "\n";
    printSeparator();
    botSay("Let's play a number guessing game!");
    cout << "\n";

    int lo = 1, hi = 100;
    int secret = randomInt(lo, hi);
    int attempts = 0;
    const int maxAttempts = 7;

    botPrint("I'm thinking of a number between " + to_string(lo) + " and " + to_string(hi) + ".");
    botPrint("You have " + Color::BOLD + to_string(maxAttempts) + Color::RESET + " attempts. Good luck!\n");

    while (attempts < maxAttempts) {
        int guess = getUserInt("Guess #" + to_string(attempts + 1) + ": ");
        ++attempts;

        if (guess == secret) {
            cout << "\n";
            successMsg("Correct! You got it in " + to_string(attempts) + " attempt(s)!");
            if (attempts <= 3) botPrint("Impressive! You're a natural.");
            else if (attempts <= 5) botPrint("Well done!");
            else botPrint("Just in time!");
            return;
        } else if (guess < secret) {
            botPrint(Color::YELLOW + "Too low!" + Color::RESET +
                     " (" + to_string(maxAttempts - attempts) + " left)");
        } else {
            botPrint(Color::YELLOW + "Too high!" + Color::RESET +
                     " (" + to_string(maxAttempts - attempts) + " left)");
        }
    }

    cout << "\n";
    errorMsg("Out of attempts! The number was " + Color::BOLD + to_string(secret) + Color::RESET + ".");
    botPrint("Better luck next time!");
}

// 8. To-Do List
void featureTodoList() {
    cout << "\n";
    printSeparator();
    botSay("To-Do List Manager");
    cout << "\n";

    while (true) {
        cout << Color::BRIGHT_WHITE
             << "    " << Color::YELLOW << "1" << Color::RESET << " View tasks    "
             << Color::YELLOW << "2" << Color::RESET << " Add task    "
             << Color::YELLOW << "3" << Color::RESET << " Remove task    "
             << Color::YELLOW << "4" << Color::RESET << " Clear all    "
             << Color::YELLOW << "0" << Color::RESET << " Back\n\n";

        int choice = getUserInt("Action: ");

        if (choice == 0) return;

        if (choice == 1) {
            if (todoList.empty()) {
                botPrint("Your to-do list is empty. Time to relax!");
            } else {
                cout << "\n";
                for (size_t i = 0; i < todoList.size(); ++i) {
                    cout << Color::BRIGHT_CYAN << "    [" << (i + 1) << "] "
                         << Color::RESET << todoList[i] << "\n";
                }
            }
            cout << "\n";
        } else if (choice == 2) {
            string task = getUserInput("New task: ");
            if (!task.empty()) {
                todoList.push_back(task);
                successMsg("Added: " + task);
            }
            cout << "\n";
        } else if (choice == 3) {
            if (todoList.empty()) {
                botPrint("Nothing to remove.");
            } else {
                for (size_t i = 0; i < todoList.size(); ++i) {
                    cout << Color::DIM << "    [" << (i + 1) << "] "
                         << Color::RESET << todoList[i] << "\n";
                }
                int idx = getUserInt("Remove # (0 to cancel): ");
                if (idx > 0 && idx <= static_cast<int>(todoList.size())) {
                    string removed = todoList[idx - 1];
                    todoList.erase(todoList.begin() + (idx - 1));
                    successMsg("Removed: " + removed);
                } else if (idx != 0) {
                    errorMsg("Invalid index.");
                }
            }
            cout << "\n";
        } else if (choice == 4) {
            todoList.clear();
            successMsg("To-do list cleared.");
            cout << "\n";
        }
    }
}

// 9. Date & Time
void featureDateTime() {
    cout << "\n";
    printSeparator();

    auto now = chrono::system_clock::now();
    time_t t = chrono::system_clock::to_time_t(now);
    struct tm* lt = localtime(&t);

    char dateBuf[64], timeBuf[64];
    strftime(dateBuf, sizeof(dateBuf), "%A, %B %d, %Y", lt);
    strftime(timeBuf, sizeof(timeBuf), "%I:%M:%S %p", lt);

    cout << "\n";
    cout << Color::BRIGHT_WHITE << "    Date:  " << Color::BRIGHT_CYAN << dateBuf << "\n";
    cout << Color::BRIGHT_WHITE << "    Time:  " << Color::BRIGHT_CYAN << timeBuf << "\n";
    cout << Color::RESET << "\n";
}

// 10. Word / Character Counter
void featureWordCounter() {
    cout << "\n";
    printSeparator();
    botSay("Word & Character Counter");
    cout << "\n";

    string text = getUserInput("Enter your text: ");

    int chars = static_cast<int>(text.size());
    int charsNoSpace = 0;
    int words = 0;
    int sentences = 0;
    bool inWord = false;

    for (char c : text) {
        if (!isspace(static_cast<unsigned char>(c))) ++charsNoSpace;
        if (isspace(static_cast<unsigned char>(c))) {
            if (inWord) { ++words; inWord = false; }
        } else {
            inWord = true;
        }
        if (c == '.' || c == '!' || c == '?') ++sentences;
    }
    if (inWord) ++words;

    cout << "\n";
    cout << Color::BRIGHT_WHITE << "    Characters (with spaces):    "
         << Color::BRIGHT_GREEN << chars << "\n";
    cout << Color::BRIGHT_WHITE << "    Characters (no spaces):      "
         << Color::BRIGHT_GREEN << charsNoSpace << "\n";
    cout << Color::BRIGHT_WHITE << "    Words:                       "
         << Color::BRIGHT_GREEN << words << "\n";
    cout << Color::BRIGHT_WHITE << "    Sentences (approx):          "
         << Color::BRIGHT_GREEN << sentences << "\n";
    cout << Color::RESET;
}

// 11. Dice Roller
void featureDiceRoller() {
    cout << "\n";
    printSeparator();
    botSay("Dice Roller!");
    cout << "\n";

    int numDice = getUserInt("How many dice? (1-20): ");
    numDice = max(1, min(numDice, 20));
    int sides = getUserInt("How many sides per die? (2-100): ");
    sides = max(2, min(sides, 100));

    cout << "\n";
    int total = 0;
    cout << Color::BRIGHT_WHITE << "    Rolling " << numDice << "d" << sides << ":  ";
    for (int i = 0; i < numDice; ++i) {
        int roll = randomInt(1, sides);
        total += roll;
        if (i > 0) cout << " + ";
        cout << Color::BRIGHT_YELLOW << roll;
    }
    cout << Color::RESET << "\n";
    cout << Color::BRIGHT_WHITE << "    Total: "
         << Color::BOLD << Color::BRIGHT_GREEN << total
         << Color::RESET << "\n";
}

// 12. Fun Fact
void featureFunFact() {
    cout << "\n";
    printSeparator();
    int idx = randomInt(0, static_cast<int>(funFacts.size()) - 1);
    cout << "\n";
    cout << Color::BRIGHT_YELLOW << "    Did you know?\n" << Color::RESET;
    cout << Color::WHITE << "    " << funFacts[idx] << "\n\n";
}

// ─────────────────────────────────────────────────────────────────────────────
//  Main Menu
// ─────────────────────────────────────────────────────────────────────────────

void printWelcomeBanner() {
    cout << "\n";
    printBoxTop(62);
    printBoxEmpty(62);
    printBoxLine(Color::BOLD + Color::BRIGHT_CYAN +
                 "       C++ Chat Bot  v3.0" + Color::RESET, 62);
    printBoxLine(Color::DIM +
                 "       Modern Console Assistant" + Color::RESET, 62);
    printBoxEmpty(62);
    printBoxLine(Color::DIM +
                 "  Original concept by Yunus E. V." + Color::RESET, 62);
    printBoxLine(Color::DIM +
                 "  Modernized & expanded edition" + Color::RESET, 62);
    printBoxEmpty(62);
    printBoxBottom(62);
    cout << "\n";
}

void printMenu() {
    cout << "\n";
    printDoubleSeparator(62);
    cout << Color::BOLD << Color::BRIGHT_WHITE
         << "  MAIN MENU\n" << Color::RESET;
    printSeparator(62);

    auto item = [](int n, const string& label) {
        cout << Color::BRIGHT_YELLOW << "    " << setw(2) << right << n
             << Color::RESET << "  " << Color::WHITE << label
             << Color::RESET << "\n";
    };

    item(1,  "Calculator           (+, -, *, /, ^, %, sqrt, cbrt)");
    item(2,  "Unit Converter       (temp, length, weight)");
    item(3,  "Presidents List      (US & Turkish)");
    item(4,  "Penguin Species      (18 species)");
    item(5,  "Random Quote");
    item(6,  "Clean Your Room!     (motivational nag)");
    item(7,  "Number Guessing Game");
    item(8,  "To-Do List Manager");
    item(9,  "Date & Time");
    item(10, "Word & Character Counter");
    item(11, "Dice Roller");
    item(12, "Random Fun Fact");

    cout << "\n";
    cout << Color::BRIGHT_RED << "     0" << Color::RESET
         << "  " << Color::DIM << "Exit" << Color::RESET << "\n";
    printDoubleSeparator(62);
    cout << "\n";
}

// ─────────────────────────────────────────────────────────────────────────────
//  Entry Point
// ─────────────────────────────────────────────────────────────────────────────

int main() {
    printWelcomeBanner();

    string userName = getUserInput("What's your name? ");
    if (userName.empty()) userName = "Friend";

    cout << "\n";
    botSay("Nice to meet you, " + userName + "!");
    botSay("I'm your modern C++ assistant. Let me show you what I can do.\n");

    bool running = true;
    while (running) {
        printMenu();
        int choice = getUserInt("Choose an option: ");

        switch (choice) {
            case 1:  featureCalculator();     break;
            case 2:  featureUnitConverter();   break;
            case 3:  featurePresidents();      break;
            case 4:  featurePenguins();        break;
            case 5:  featureQuote();           break;
            case 6:  featureCleanRoom();       break;
            case 7:  featureGuessGame();       break;
            case 8:  featureTodoList();        break;
            case 9:  featureDateTime();        break;
            case 10: featureWordCounter();     break;
            case 11: featureDiceRoller();      break;
            case 12: featureFunFact();         break;
            case 0:
                cout << "\n";
                botSay("Goodbye, " + userName + "! Have a great day!");
                cout << "\n";
                running = false;
                break;
            default:
                errorMsg("Invalid option. Please choose 0-12.");
                break;
        }
    }

    return 0;
}
