
#include <iostream>
#include <fstream>
#include <string>
#include <cctype>

using namespace std;

void printFile(const string& filename)
{
    ifstream in(filename);
    if (!in)
    {
        cout << "Файл " << filename << " не открыт" << endl;
        return;
    }
    char ch;
    while (in.get(ch))
        cout.put(ch);
}


void countEmptyNonEmpty(const string& filename, long& emptyCnt, long& nonEmptyCnt)
{
    emptyCnt = nonEmptyCnt = 0;
    ifstream in(filename, ios::binary);
    if (!in)
    {
        cout << "Файл " << filename << " не открыт" << endl;
        return;
    }
    char ch;
    while (in.get(ch))
    {
        unsigned char uc = static_cast<unsigned char>(ch);
        if (isspace(uc) || iscntrl(uc))
            emptyCnt++;
        else
            nonEmptyCnt++;
    }
}


void findSubstring(const string& filename, const string& target, const string& resultFile)
{
    ifstream in(filename);
    ofstream out(resultFile);
    if (!in)
    {
        cout << "Файл " << filename << " не открыт" << endl;
        return;
    }
    string line;
    int lineNum = 0;
    int found = 0;
    while (getline(in, line))
    {
        lineNum++;
        size_t pos = line.find(target);
        while (pos != string::npos)
        {
            out << "строка " << lineNum << ", позиция " << pos + 1
                << ": \"" << line << "\"" << endl;
            found++;
            pos = line.find(target, pos + 1);
        }
    }
    out << "---\nВсего найдено вхождений подстроки \"" << target << "\": " << found << endl;
}


void relocatePageNumbers(const string& filename, const string& outFilename)
{
    ifstream in(filename, ios::binary);
    if (!in)
    {
        cout << "Файл " << filename << " не открыт" << endl;
        return;
    }
    string content((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());

    ofstream out(outFilename, ios::binary);
    size_t start = 0;
    bool firstPage = true;

    while (start <= content.size())
    {
        size_t ffPos = content.find('\f', start);
        string page = (ffPos == string::npos)
            ? content.substr(start)
            : content.substr(start, ffPos - start);

        
        size_t nl = page.find('\n');
        string firstLine = (nl == string::npos) ? page : page.substr(0, nl);
        string rest = (nl == string::npos) ? "" : page.substr(nl + 1);

        
        string number;
        for (char c : firstLine)
            if (isdigit(static_cast<unsigned char>(c)))
                number += c;

        if (!firstPage)
            out << '\f';
        firstPage = false;

        out << rest;
        if (!rest.empty() && rest.back() != '\n')
            out << '\n';
        if (!number.empty())
            out << number << '\n';

        if (ffPos == string::npos)
            break;
        start = ffPos + 1;
    }
}


bool cipherFile(const string& inFilename, const string& outFilename, const string& key)
{
    if (key.empty())
    {
        cout << "Ключ шифрования не может быть пустым" << endl;
        return false;
    }
    ifstream in(inFilename, ios::binary);
    if (!in)
    {
        cout << "Файл " << inFilename << " не открыт" << endl;
        return false;
    }
    ofstream out(outFilename, ios::binary);

    char ch;
    size_t i = 0;
    while (in.get(ch))
    {
        char c = static_cast<char>(ch ^ key[i % key.size()]);
        out.put(c);
        i++;
    }
    return true;
}

bool filesEqual(const string& f1name, const string& f2name)
{
    ifstream f1(f1name, ios::binary), f2(f2name, ios::binary);
    if (!f1 || !f2) return false;
    char c1, c2;
    while (f1.get(c1))
    {
        if (!f2.get(c2) || c1 != c2) return false;
    }
    return !f2.get(c2);
}

int main(int argc, char* argv[])
{

    if (argc == 4)
    {
        string in = argv[1], out = argv[2], key = argv[3];
        if (cipherFile(in, out, key))
            cout << "Файл \"" << in << "\" обработан ключом \"" << key
            << "\" -> \"" << out << "\"" << endl;
        return 0;
    }
    if (argc != 1)
    {
        cout << "Использование: " << argv[0] << " <входной_файл> <выходной_файл> <ключ>\n"
            << "или запуск без параметров - демонстрация всех пунктов задания." << endl;
        return 1;
    }

    cout << "===== Демонстрация: Лабораторная работа 5 =====\n\n";

    {
        ofstream demo("demo.txt", ios::binary);
        demo << "- 1 -\n";
        demo << "Это первая строка первой стра-\nницы текста.\n";
        demo << "Вторая строка, тестовая строка для поиска.\n";
        demo << '\f';
        demo << "- 2 -\n";
        demo << "Текст второй страницы.\n";
        demo << "Ещё одна строка с поиском.\n";
    }

    cout << "--- 1) Содержимое demo.txt ---\n";
    printFile("demo.txt");
    cout << "\n\n";

    cout << "--- 2) Подсчёт пустых/непустых символов ---\n";
    long e, ne;
    countEmptyNonEmpty("demo.txt", e, ne);
    cout << "Пустых символов: " << e << ", непустых: " << ne << "\n\n";

    cout << "--- 3) Поиск подстроки \"строка\" -> search_result.txt ---\n";
    findSubstring("demo.txt", "строка", "search_result.txt");
    printFile("search_result.txt");
    cout << "\n";

    cout << "--- 4) Перенос номеров страниц -> pages_result.txt ---\n";
    relocatePageNumbers("demo.txt", "pages_result.txt");
    printFile("pages_result.txt");
    cout << "\n\n";

    cout << "--- 5-6) Шифрование/дешифрование (XOR), ключ \"KEY123\" ---\n";
    string key = "KEY123";
    cipherFile("demo.txt", "encrypted.dat", key);
    cipherFile("encrypted.dat", "decrypted.txt", key);
    cout << "Зашифровано в encrypted.dat, расшифровано в decrypted.txt\n";
    cout << "Проверка: расшифрованный файл "
        << (filesEqual("demo.txt", "decrypted.txt") ? "ТОЧНО СОВПАДАЕТ" : "НЕ совпадает")
        << " с исходным.\n\n";

    cout << "Для работы из командной строки:\n  " << argv[0]
        << " <входной_файл> <выходной_файл> <ключ>\n";
    return 0;
}
