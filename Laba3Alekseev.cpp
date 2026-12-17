#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <windows.h>
using namespace std;

bool pu(char c) {
    string p = ".,!?;:-()\"'";
    for (int i = 0; i < (int)p.length(); i++) {
        if (c == p[i]) return true;
    }
    return false;
}
bool ws(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}
bool gr(string a, string b) {
    int len = (a.length() < b.length()) ? (int)a.length() : (int)b.length();
    for (int i = 0; i < len; i++) {
        if (a[i] != b[i]) return a[i] > b[i];
    }
    return a.length() > b.length();
}
string ed(string s) {
    string tmp = "";
    int n = (int)s.length();
    int i = 0;
    while (i < n && ws(s[i])) i++;
    while (i < n) {
        char c = s[i];
        if (ws(c)) {
            if (tmp.length() > 0 && tmp[tmp.length() - 1] != ' ') {
                tmp += ' ';
            }
            i++;
        }
        else if (pu(c)) {
            if (tmp.length() > 0 && tmp[tmp.length() - 1] == ' ') {
                tmp.pop_back();
            }
            if (c == '.') {
                int cnt = 0;
                while (i + cnt < n && s[i + cnt] == '.') cnt++;
                if (cnt >= 3) tmp += "...";
                else tmp += '.';
                i += cnt;
                while (i < n && pu(s[i])) i++;
            }
            else {
                tmp += c;
                while (i < n && pu(s[i])) i++;
            }
        }
        else {
            tmp += c;
            i++;
        }
    }
    if (tmp.length() > 0 && tmp[tmp.length() - 1] == ' ') {
        tmp.pop_back();
    }
    string res = "";
    bool newWord = true;
    bool fixWord = false;
    for (int j = 0; j < (int)tmp.length(); j++) {
        char c = tmp[j];
        if (ws(c) || pu(c)) {
            newWord = true;
            fixWord = false;
            res += c;
        }
        else {
            if (newWord) {
                newWord = false;
                if (c >= 'a' && c <= 'z') {
                    fixWord = true;
                    res += (char)(c - 32);
                }
                else {
                    fixWord = false;
                    res += c;
                }
            }
            else {
                if (fixWord && c >= 'A' && c <= 'Z') {
                    res += (char)(c + 32);
                }
                else {
                    res += c;
                }
            }
        }
    }
    return res;
}
vector<string> sp(string s) {
    vector<string> words;
    string cur = "";
    for (int i = 0; i < (int)s.length(); i++) {
        char c = s[i];
        if (ws(c) || pu(c)) {
            if (cur.length() > 0) {
                words.push_back(cur);
                cur = "";
            }
        }
        else {
            cur += c;
        }
    }
    if (cur.length() > 0) {
        words.push_back(cur);
    }
    return words;
}
void ve(vector<string> v) {
    if (v.empty()) {
        cout << "нет подходящих слав\n";
        return;
    }
    for (int i = 0; i < (int)v.size(); i++) {
        cout << v[i] << (i + 1 < (int)v.size() ? " " : "");
    }
    cout << "\n";
}
vector<string> f1(vector<string> words) {
    vector<string> res;
    for (int i = (int)words.size() - 1; i >= 0; i--) {
        res.push_back(words[i]);
    }
    return res;
}
vector<string> f2(vector<string> words) {
    vector<string> sorted = words;
    int n = (int)sorted.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (gr(sorted[j], sorted[j + 1])) {
                string t = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = t;
            }
        }
    }
    return sorted;
}
vector<string> f3(vector<string> words) {
    vector<string> noDigits;
    for (int i = 0; i < (int)words.size(); i++) {
        bool hasDigit = false;
        for (int j = 0; j < (int)words[i].length(); j++) {
            if (words[i][j] >= '0' && words[i][j] <= '9') {
                hasDigit = true;
                break;
            }
        }
        if (!hasDigit) noDigits.push_back(words[i]);
    }
    return noDigits;
}
vector<string> f4(vector<string> words) {
    vector<string> sameLetters;
    for (int i = 0; i < (int)words.size(); i++) {
        string w = words[i];
        bool ok = false;
        for (int j = 0; j < (int)w.length(); j++) {
            char c1 = w[j];
            if (c1 >= 'A' && c1 <= 'Z') c1 = (char)(c1 + 32);
            if (!(c1 >= 'a' && c1 <= 'z')) continue;

            for (int k = j + 1; k < (int)w.length(); k++) {
                char c2 = w[k];
                if (c2 >= 'A' && c2 <= 'Z') c2 = (char)(c2 + 32);
                if (c1 == c2) {
                    ok = true;
                    break;
                }
            }
            if (ok) break;
        }
        if (ok) sameLetters.push_back(w);
    }
    return sameLetters;
}
vector<string> f5(vector<string> words) {
    vector<string> firstRep;
    for (int i = 0; i < (int)words.size(); i++) {
        string w = words[i];
        if (w.length() < 2) continue;
        char first = w[0];
        if (first >= 'A' && first <= 'Z') first = (char)(first + 32);
        if (!(first >= 'a' && first <= 'z')) continue;

        bool ok = false;
        for (int j = 1; j < (int)w.length(); j++) {
            char c = w[j];
            if (c >= 'A' && c <= 'Z') c = (char)(c + 32);
            if (c == first) {
                ok = true;
                break;
            }
        }
        if (ok) firstRep.push_back(w);
    }
    return firstRep;
}
vector<string> f6(vector<string> words) {
    vector<string> onlyL, onlyD, both, grouped;
    for (int i = 0; i < (int)words.size(); i++) {
        bool hasL = false, hasD = false;
        for (int j = 0; j < (int)words[i].length(); j++) {
            char c = words[i][j];
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) hasL = true;
            if (c >= '0' && c <= '9') hasD = true;
        }
        if (hasL && !hasD) onlyL.push_back(words[i]);
        else if (!hasL && hasD) onlyD.push_back(words[i]);
        else if (hasL && hasD) both.push_back(words[i]);
    }
    for (int i = 0; i < (int)onlyL.size(); i++) grouped.push_back(onlyL[i]);
    for (int i = 0; i < (int)onlyD.size(); i++) grouped.push_back(onlyD[i]);
    for (int i = 0; i < (int)both.size(); i++) grouped.push_back(both[i]);
    return grouped;
}
vector<string> f7(vector<string> words) {
    vector<string> cap = words;
    for (int i = 0; i < (int)cap.size(); i++) {
        for (int j = 0; j < (int)cap[i].length(); j++) {
            char c = cap[i][j];
            if (c >= 'a' && c <= 'z') {
                cap[i][j] = (char)(c - 32);
                break;
            }
            if (c >= 'A' && c <= 'Z') break;
        }
    }
    return cap;
}
vector<int> f8(vector<string> words) {
    vector<int> lens;
    for (int i = 0; i < (int)words.size(); i++) {
        lens.push_back((int)words[i].length());
    }
    return lens;
}
vector<string> f9(vector<string> words, string delChars) {
    vector<string> afterDel;
    for (int i = 0; i < (int)words.size(); i++) {
        string nw = "";
        for (int j = 0; j < (int)words[i].length(); j++) {
            bool skip = false;
            for (int k = 0; k < (int)delChars.length(); k++) {
                if (words[i][j] == delChars[k]) {
                    skip = true;
                    break;
                }
            }
            if (!skip) nw += words[i][j];
        }
        afterDel.push_back(nw);
    }
    return afterDel;
}
vector<string> f10(vector<string> words) {
    vector<string> numToLet = words;
    for (int i = 0; i < (int)numToLet.size(); i++) {
        for (int j = 0; j < (int)numToLet[i].length(); j++) {
            char c = numToLet[i][j];
            if (c >= '1' && c <= '9') {
                numToLet[i][j] = (char)('a' + (c - '1'));
            }
        }
    }
    return numToLet;
}
vector<string> f11(vector<string> words) {
    vector<string> digEnd = words;
    for (int i = 0; i < (int)digEnd.size(); i++) {
        string lPart = "", dPart = "";
        for (int j = 0; j < (int)digEnd[i].length(); j++) {
            char c = digEnd[i][j];
            if (c >= '0' && c <= '9') dPart += c;
            else lPart += c;
        }
        digEnd[i] = lPart + dPart;
    }
    return digEnd;
}
void f12(vector<string> words) {
    for (int i = 0; i < (int)words.size(); i++) {
        for (int j = 0; j < (int)words[i].length(); j++) {
            cout << words[i][j] << "\n";
        }
        cout << "---\n";
    }
}
void f13(vector<string> words) {
    int n = (int)words.size();
    int cols = (n <= 6) ? 2 : 3;
    int width = 14;
    for (int i = 0; i < n; i++) {
        int spaces = width - (int)words[i].length();
        if (spaces < 1) spaces = 1;
        for (int s = 0; s < spaces; s++) cout << ' ';
        cout << words[i];
        if ((i + 1) % cols == 0 || i + 1 == n) cout << "\n";
    }
}
vector<int> z(string text, string pat) {
    vector<int> pos;
    int n = (int)text.length();
    int m = (int)pat.length();
    if (m == 0 || m > n) return pos;
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && text[i + j] == pat[j]) j++;
        if (j == m) pos.push_back(i);
    }
    return pos;
}
vector<int> km(string text, string pat) {
    vector<int> pos;
    int n = (int)text.length();
    int m = (int)pat.length();
    if (m == 0 || m > n) return pos;
    vector<int> pi(m, 0);
    int k = 0;
    for (int i = 1; i < m; i++) {
        while (k > 0 && pat[k] != pat[i]) k = pi[k - 1];
        if (pat[k] == pat[i]) k++;
        pi[i] = k;
    }
    int q = 0;
    for (int i = 0; i < n; i++) {
        while (q > 0 && pat[q] != text[i]) q = pi[q - 1];
        if (pat[q] == text[i]) q++;
        if (q == m) {
            pos.push_back(i - m + 1);
            q = pi[q - 1];
        }
    }
    return pos;
}
vector<int> bm(string text, string pat) {
    vector<int> pos;
    int n = (int)text.length();
    int m = (int)pat.length();
    if (m == 0 || m > n) return pos;
    vector<int> stopTable(256, -1);
    for (int i = 0; i < m; i++) {
        stopTable[(unsigned char)pat[i]] = i;
    }
    int s = 0;
    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0 && pat[j] == text[s + j]) j--;

        if (j < 0) {
            pos.push_back(s);
            if (s + m < n) {
                int shift = m - stopTable[(unsigned char)text[s + m]];
                s += (shift > 0) ? shift : 1;
            }
            else {
                s += 1;
            }
        }
        else {
            int shift = j - stopTable[(unsigned char)text[s + j]];
            s += (shift > 0) ? shift : 1;
        }
    }
    return pos;
}
void pos(string name, vector<int> pos) {
    cout << "  " << name << ": ";
    if (pos.empty()) {
        cout << "не найдено\n";
        return;
    }
    for (int i = 0; i < (int)pos.size(); i++) {
        cout << pos[i] << (i + 1 < (int)pos.size() ? ", " : "");
    }
    cout << "\n";
}
void Ma(vector<string>& texts, vector<string>& pats) {
    string shortT = "abracadabra abracadabra";
    string bigT = "";
    for (int i = 0; i < 1000; i++) bigT += "abcdabceab";
    bigT += "targetword";
    texts.push_back(shortT);
    pats.push_back("abra");
    texts.push_back(bigT);
    pats.push_back("abc");
    texts.push_back(bigT);
    pats.push_back("targetword");
}
void t5(string text) {
    cout << "\n--- 5. поиск подстроки ---\n";
    cout << "текст: \"" << text << "\"\n";
    cout << "введите подстроку для поиска (на латинице): ";
    string pat;
    cin.ignore();
    getline(cin, pat);
    const int RUNS = 1000;
    vector<int> r1, r2, r3;
    auto t1 = chrono::steady_clock::now();
    for (int i = 0; i < RUNS; i++) r1 = z(text, pat);
    auto t2 = chrono::steady_clock::now();
    auto t3 = chrono::steady_clock::now();
    for (int i = 0; i < RUNS; i++) r2 = km(text, pat);
    auto t4 = chrono::steady_clock::now();
    auto t5 = chrono::steady_clock::now();
    for (int i = 0; i < RUNS; i++) r3 = bm(text, pat);
    auto t6 = chrono::steady_clock::now();
    cout << "\nнайденные позиции:\n";
    pos("линейный ", r1);
    pos("кмп      ", r2);
    pos("бойер-мур", r3);
    if (r1 == r2 && r2 == r3) {
        cout << "результаты всех трех алгоритмов совпали.\n";
    }
    else {
        cout << "ошибка: обнаружено расхождение в результатах поиска!\n";
    }
    cout << "\nсреднее время (по " << RUNS << " прогонам):\n";
    cout << "  линейный:  " << chrono::duration_cast<chrono::nanoseconds>(t2 - t1).count() / RUNS << " нс\n";
    cout << "  кмп:       " << chrono::duration_cast<chrono::nanoseconds>(t4 - t3).count() / RUNS << " нс\n";
    cout << "  бойер-мур: " << chrono::duration_cast<chrono::nanoseconds>(t6 - t5).count() / RUNS << " нс\n";
    cout << "\nзапустить серию замеров на текстах и образцах разной длины? (1 - да, 0 - нет): ";
    int ans;
    cin >> ans;
    if (ans == 1) {
        vector<string> bT, bPats;
        Ma(bT, bPats);
        for (int k = 0; k < (int)bT.size(); k++) {
            vector<int> br1, br2, br3;
            auto b1 = chrono::steady_clock::now();
            for (int i = 0; i < RUNS; i++) br1 = z(bT[k], bPats[k]);
            auto b2 = chrono::steady_clock::now();
            auto b3 = chrono::steady_clock::now();
            for (int i = 0; i < RUNS; i++) br2 = km(bT[k], bPats[k]);
            auto b4 = chrono::steady_clock::now();
            auto b5 = chrono::steady_clock::now();
            for (int i = 0; i < RUNS; i++) br3 = bm(bT[k], bPats[k]);
            auto b6 = chrono::steady_clock::now();
            cout << "\nтест " << k + 1 << " (текст: " << bT[k].length() << " симв., образец: \"" << bPats[k] << "\"):\n";
            if (!(br1 == br2 && br2 == br3)) {
                cout << "  ошибка: расхождение позиций в тесте!\n";
            }
            cout << "  линейный:  " << chrono::duration_cast<chrono::nanoseconds>(b2 - b1).count() / RUNS << " нс\n";
            cout << "  кмп:       " << chrono::duration_cast<chrono::nanoseconds>(b4 - b3).count() / RUNS << " нс\n";
            cout << "  бойер-мур: " << chrono::duration_cast<chrono::nanoseconds>(b6 - b5).count() / RUNS << " нс\n";
        }
    }
}
string ca(string s, int shift, bool encode) {
    if (!encode) shift = -shift;
    int k = ((shift % 26) + 26) % 26;
    string res = "";

    for (int i = 0; i < (int)s.length(); i++) {
        char c = s[i];
        if (c >= 'A' && c <= 'Z') {
            res += (char)('A' + (c - 'A' + k) % 26);
        }
        else if (c >= 'a' && c <= 'z') {
            res += (char)('a' + (c - 'a' + k) % 26);
        }
        else {
            res += c;
        }
    }
    return res;
}
void tCa() {
    cout << "\n идз 13. шифр цезаря \n";
    cin.ignore();
    string s = "";
    while (true) {
        cout << "введите строку на латинице: ";
        if (!getline(cin, s)) {
            cin.clear();
            cin.ignore();
            cout << "ошибка: пишите только на латиниц\n";
            continue;
        }
        bool ok = !s.empty();
        for (int i = 0; i < (int)s.length(); i++) {
            unsigned char c = (unsigned char)s[i];
            if (c < 32 || c > 126) ok = false;
        }
        if (ok) break;
        cout << "ошибка: введите непустую строку на латинице\n";
    }
    int k;
    cout << "введите сдвиг (число): ";
    cin >> k;
    string enc = ca(s, k, true);
    string dec = ca(enc, k, false);
    cout << "зашифровано:  " << enc << "\n";
    cout << "расшифровано: " << dec << "\n";
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    cout << "выберите способ ввода:\n";
    cout << "1 - с клавиатуры\n";
    cout << "2 - из файла input.txt\n";
    cout << "выбор: ";
    int choice;
    cin >> choice;
    cin.ignore();
    string raw = "";
    if (choice == 1) {
        while (true) {
            cout << "введите слова на латинице с точкой в конце:\n";
            if (!getline(cin, raw)) {
                cin.clear();
                cin.ignore();
                cout << "ошибка: пишите только на латиниц\n\n";
                continue;
            }
            bool onlyLatin = !raw.empty();
            for (int i = 0; i < (int)raw.length(); i++) {
                unsigned char c = (unsigned char)raw[i];
                if (c < 32 || c > 126) onlyLatin = false;
            }
            if (!onlyLatin) {
                cout << "ошибка: ввод должен быть на латинице\n\n";
            }
            else if (raw[raw.length() - 1] != '.') {
                cout << "ошибка: в конце должна стоять точка\n\n";
            }
            else {
                break;
            }
        }
    }
    else if (choice == 2) {
        ifstream fin("input.txt");
        if (!fin.is_open()) {
            cout << "файл input.txt не найден, берем тестовую строку.\n";
            raw = "   pRiMeR   hello123   world   aBc   test1   789   alpha   .   ";
        }
        else {
            string line;
            while (getline(fin, line)) {
                if (!raw.empty()) raw += ' ';
                raw += line;
            }
            fin.close();
            cout << "из файла: \"" << raw << "\"\n";
        }
    }
    else {
        raw = "   pRiMeR   hello123   world   aBc   test1   789   alpha   .   ";
    }
    string text = ed(raw);
    cout << "\n--- 2. отредактированный текст ---\n" << text << "\n";
    vector<string> words = sp(text);
    if (words.empty()) {
        cout << "слов нет.\n";
        return 0;
    }
    while (true) {
        cout << "\n--- меню ---\n";
        cout << "1  - обратный порядок слов\n";
        cout << "2  - по алфавиту\n";
        cout << "3  - без цифр\n";
        cout << "4  - есть одинаковые буквы\n";
        cout << "5  - первая буква повторяется\n";
        cout << "6  - группировка (буквы, цифры, смешанные)\n";
        cout << "7  - первая буква прописная\n";
        cout << "8  - длины слов\n";
        cout << "9  - удалить заданные символы\n";
        cout << "10 - заменить цифры 1..9 на буквы\n";
        cout << "11 - цифры в конец слов\n";
        cout << "12 - вертикальный вывод\n";
        cout << "13 - вывод в 2 или 3 колонки\n";
        cout << "14 - поиск подстроки\n";
        cout << "15 - идз 13 (шифр цезаря)\n";
        cout << "0  - выход\n";
        cout << "выбор: ";
        int cmd;
        cin >> cmd;
        if (cmd == 0) break;
        else if (cmd == 1) ve(f1(words));
        else if (cmd == 2) ve(f2(words));
        else if (cmd == 3) ve(f3(words));
        else if (cmd == 4) ve(f4(words));
        else if (cmd == 5) ve(f5(words));
        else if (cmd == 6) ve(f6(words));
        else if (cmd == 7) ve(f7(words));
        else if (cmd == 8) {
            vector<int> l = f8(words);
            for (int i = 0; i < (int)words.size(); i++) cout << words[i] << " (" << l[i] << ") ";
            cout << "\n";
        }
        else if (cmd == 9) {
            string delChars;
            cout << "введите символы для удаления: ";
            cin >> delChars;
            ve(f9(words, delChars));
        }
        else if (cmd == 10) ve(f10(words));
        else if (cmd == 11) ve(f11(words));
        else if (cmd == 12) f12(words);
        else if (cmd == 13) f13(words);
        else if (cmd == 14) t5(text);
        else if (cmd == 15) tCa();
        else cout << "нет такого пункта\n";
    }
    return 0;
}
