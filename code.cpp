#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

struct Variable {
    int type; // 0 for int, 1 for string
    int int_val;
    string str_val;
    int depth;
};

unordered_map<string, vector<Variable>> var_map;
vector<vector<string>> scope_vars;

Variable* find_var(const string& name) {
    auto it = var_map.find(name);
    if (it != var_map.end() && !it->second.empty()) {
        return &(it->second.back());
    }
    return nullptr;
}

string read_rest_of_line() {
    string s;
    getline(cin, s);
    int start = 0;
    while (start < s.length() && (s[start] == ' ' || s[start] == '	' || s[start] == '')) start++;
    int end = s.length() - 1;
    while (end >= start && (s[end] == ' ' || s[end] == '	' || s[end] == '')) end--;
    if (start > end) return "";
    return s.substr(start, end - start + 1);
}

bool is_valid_int(const string& s) {
    if (s.empty()) return false;
    int start = 0;
    if (s[0] == '-') {
        if (s.length() == 1) return false;
        start = 1;
    }
    for (int i = start; i < s.length(); i++) {
        if (!isdigit(s[i])) return false;
    }
    return true;
}

bool is_valid_string(const string& s) {
    if (s.length() < 2) return false;
    if (s.front() != '"' || s.back() != '"') return false;
    for (int i = 1; i < s.length() - 1; i++) {
        if (s[i] == '"') return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    scope_vars.push_back({});

    for (int i = 0; i < n; i++) {
        string cmd;
        cin >> cmd;
        if (cmd == "Declare") {
            string type, name;
            cin >> type >> name;
            string value = read_rest_of_line();
            
            if (type != "int" && type != "string") {
                cout << "Invalid operation\n";
                continue;
            }
            Variable* existing = find_var(name);
            if (existing && existing->depth == scope_vars.size()) {
                cout << "Invalid operation\n";
                continue;
            }
            if (type == "int") {
                if (!is_valid_int(value)) {
                    cout << "Invalid operation\n";
                    continue;
                }
                Variable v;
                v.type = 0;
                v.int_val = stoi(value);
                v.depth = scope_vars.size();
                var_map[name].push_back(v);
                scope_vars.back().push_back(name);
            } else {
                if (!is_valid_string(value)) {
                    cout << "Invalid operation\n";
                    continue;
                }
                Variable v;
                v.type = 1;
                v.str_val = value.substr(1, value.length() - 2);
                v.depth = scope_vars.size();
                var_map[name].push_back(v);
                scope_vars.back().push_back(name);
            }
        } else if (cmd == "Add") {
            string res, v1, v2;
            cin >> res >> v1 >> v2;
            Variable* r = find_var(res);
            Variable* var1 = find_var(v1);
            Variable* var2 = find_var(v2);
            if (!r || !var1 || !var2) {
                cout << "Invalid operation\n";
                continue;
            }
            if (r->type != var1->type || r->type != var2->type) {
                cout << "Invalid operation\n";
                continue;
            }
            if (r->type == 0) {
                r->int_val = var1->int_val + var2->int_val;
            } else {
                r->str_val = var1->str_val + var2->str_val;
            }
        } else if (cmd == "SelfAdd") {
            string name;
            cin >> name;
            string value = read_rest_of_line();
            Variable* v = find_var(name);
            if (!v) {
                cout << "Invalid operation\n";
                continue;
            }
            if (v->type == 0) {
                if (!is_valid_int(value)) {
                    cout << "Invalid operation\n";
                    continue;
                }
                v->int_val += stoi(value);
            } else {
                if (!is_valid_string(value)) {
                    cout << "Invalid operation\n";
                    continue;
                }
                v->str_val += value.substr(1, value.length() - 2);
            }
        } else if (cmd == "Print") {
            string name;
            cin >> name;
            Variable* v = find_var(name);
            if (!v) {
                cout << "Invalid operation\n";
                continue;
            }
            if (v->type == 0) {
                cout << name << ":" << v->int_val << "\n";
            } else {
                cout << name << ":" << v->str_val << "\n";
            }
        } else if (cmd == "Indent") {
            scope_vars.push_back({});
        } else if (cmd == "Dedent") {
            if (scope_vars.size() <= 1) {
                cout << "Invalid operation\n";
            } else {
                for (const string& name : scope_vars.back()) {
                    var_map[name].pop_back();
                }
                scope_vars.pop_back();
            }
        } else {
            cout << "Invalid operation\n";
            string dummy;
            getline(cin, dummy);
        }
    }
    return 0;
}
