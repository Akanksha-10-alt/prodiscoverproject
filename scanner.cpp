#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

struct MalwareRule
{
    string name;
    string description;
    vector<string> keywords;
};

// Read target file (binary mode)
string readFile(string filename)
{
    ifstream file(filename.c_str(), ios::binary);

    if (!file)
    {
        return "";
    }

    string content;
    char ch;

    while (file.get(ch))
    {
        content += ch;
    }

    file.close();
    return content;
}

// Load one rule file
MalwareRule loadRule(string filename)
{
    MalwareRule rule;

    ifstream file(filename.c_str());

    string line;
    bool readingRules = false;

    while (getline(file, line))
    {
        if (line.find("NAME=") == 0)
        {
            rule.name = line.substr(5);
        }
        else if (line.find("DESCRIPTION=") == 0)
        {
            rule.description = line.substr(12);
        }
        else if (line == "RULES")
        {
            readingRules = true;
        }
        else if (readingRules && line != "")
        {
            rule.keywords.push_back(line);
        }
    }

    file.close();

    return rule;
}

int main()
{
    string targetFile;

    cout << "Enter file to scan: ";
    cin >> targetFile;

    string data = readFile(targetFile);

    if (data == "")
    {
        cout << "Cannot open target file." << endl;
        return 0;
    }

    int n;

    cout << "\nEnter number of rule files: ";
    cin >> n;

    bool malwareFound = false;

    for (int i = 0; i < n; i++)
    {
        string ruleFile;

        cout << "\nEnter path of rule file " << i + 1 << ": ";
        cin >> ruleFile;

        MalwareRule rule = loadRule(ruleFile);

        bool detected = false;

        for (int j = 0; j < rule.keywords.size(); j++)
        {
            if (data.find(rule.keywords[j]) != string::npos)
            {
                detected = true;
                break;
            }
        }

        if (detected)
        {
            malwareFound = true;

            cout << "\n==========================" << endl;
            cout << "Malware Detected!" << endl;
            cout << "Name : " << rule.name << endl;
            cout << "Description : " << rule.description << endl;
            cout << "==========================" << endl;
        }
    }

    if (!malwareFound)
    {
        cout << "\nNo Malware Found." << endl;
    }

    return 0;
}