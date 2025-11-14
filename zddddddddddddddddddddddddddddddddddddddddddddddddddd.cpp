#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <unordered_map>
#include <cctype>

using namespace std;

// Безпечна нормалізація (UTF-8, українська)
string normalize(string s) {
    // Обрізаємо пробіли з кінця
    while (!s.empty() && isspace(static_cast<unsigned char>(s.back()))) s.pop_back();
    // Видаляємо крапку в кінці
    if (!s.empty() && s.back() == '.') s.pop_back();
    // Обрізаємо пробіли з початку
    size_t start = 0;
    while (start < s.size() && isspace(static_cast<unsigned char>(s[start]))) ++start;
    s = s.substr(start);
    // Нижній регістр
    for (char& c : s) c = tolower(static_cast<unsigned char>(c));
    return s;
}

int main() {
    // 1. Читання whot.txt
    ifstream qin("whot.txt");
    if (!qin) { cerr << "Не відкрито whot.txt\n"; return 1; }

    vector<string> questions;
    string line;
    while (getline(qin, line)) {
        if (!line.empty()) questions.push_back(line);
    }
    qin.close();

    if (questions.size() < 20) { cerr << "Менше 20 питань\n"; return 1; }

    // 2. Читання otvet.txt: питання → відповідь
    ifstream ain("otvet.txt");
    if (!ain) { cerr << "Не відкрито otvet.txt\n"; return 1; }

    unordered_map<string, string> answers;  // norm → відповідь
    string q, a;
    bool read_q = true;

    while (getline(ain, read_q ? q : a)) {
        if (read_q && !q.empty()) {
            string norm = normalize(q);
            if (!norm.empty()) answers[norm] = "";
        }
        else if (!read_q && !q.empty()) {
            string norm = normalize(q);
            if (!norm.empty() && answers.count(norm)) {
                answers[norm] = a;
            }
            q.clear(); a.clear();
        }
        read_q = !read_q;
    }
    ain.close();

    // 3. Випадковий вибір 20
    random_device rd;
    mt19937 g(rd());
    shuffle(questions.begin(), questions.end(), g);
    vector<string> selected(questions.begin(), questions.begin() + 20);

    // 4. Запис питань
    ofstream qout("selected_whot.txt");
    if (!qout) { cerr << "Не створено selected_whot.txt\n"; return 1; }
    for (const auto& s : selected) qout << s << '\n';
    qout.close();

    // 5. Запис відповідей
    ofstream aout("selected_otvet.txt");
    if (!aout) { cerr << "Не створено selected_otvet.txt\n"; return 1; }

    for (const auto& s : selected) {
        string norm = normalize(s);
        aout << s << '\n';
        auto it = answers.find(norm);
        aout << (it != answers.end() && !it->second.empty() ? it->second : "Відповідь відсутня") << "\n\n";
    }
    aout.close();

    cout << "Готово! Файли: selected_whot.txt, selected_otvet.txt\n";
    return 0;
}