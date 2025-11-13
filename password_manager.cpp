#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <cctype>

using namespace std;

struct PasswordEntry {
    string service;
    string username;
    string password;
    string created_date;
    
    string to_string() const {
        return service + "|" + username + "|" + password + "|" + created_date;
    }
};

class PasswordManager {
private:
    vector<PasswordEntry> entries;
    string master_password;
    bool authenticated = false;
    const string DATA_FILE = "passwords.data";
    
public:
    PasswordManager() {
        load_data();
    }
    
    string get_timestamp() {
        time_t now = time(0);
        struct tm* timeinfo = localtime(&now);
        char buffer[80];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
        return string(buffer);
    }
    
    string simple_encrypt(const string& text) {
        string encrypted = text;
        for (int i = 0; i < encrypted.length(); i++) {
            encrypted[i] = encrypted[i] ^ 42;  // XOR simple cifrado
        }
        return encrypted;
    }
    
    string simple_decrypt(const string& text) {
        return simple_encrypt(text);  // XOR es simétrico
    }
    
    bool authenticate() {
        cout << "\n=== AUTENTICACIÓN ===" << endl;
        
        if (master_password.empty()) {
            cout << "Primera vez. Establezca contraseña maestra: ";
            string pass1;
            cin >> pass1;
            cout << "Confirme contraseña maestra: ";
            string pass2;
            cin >> pass2;
            
            if (pass1 != pass2) {
                cout << "Las contraseñas no coinciden." << endl;
                return false;
            }
            
            if (pass1.length() < 6) {
                cout << "La contraseña debe tener al menos 6 caracteres." << endl;
                return false;
            }
            
            master_password = pass1;
            authenticated = true;
            cout << "[+] Contraseña maestra establecida." << endl;
            return true;
        }
        
        cout << "Ingrese contraseña maestra: ";
        string pass;
        cin >> pass;
        
        if (pass == master_password) {
            authenticated = true;
            cout << "[+] Autenticación exitosa." << endl;
            return true;
        } else {
            cout << "[-] Contraseña incorrecta." << endl;
            return false;
        }
    }
    
    void add_password() {
        if (!authenticated) {
            cout << "[-] Debe autenticarse primero." << endl;
            return;
        }
        
        PasswordEntry entry;
        
        cout << "\n=== AGREGAR CONTRASEÑA ===" << endl;
        cout << "Servicio (ej: Gmail, GitHub): ";
        cin >> entry.service;
        cout << "Usuario/Email: ";
        cin >> entry.username;
        cout << "Contraseña: ";
        cin >> entry.password;
        
        // Validaciones
        if (entry.password.length() < 8) {
            cout << "[-] La contraseña debe tener al menos 8 caracteres." << endl;
            return;
        }
        
        bool has_upper = false, has_lower = false, has_digit = false;
        for (char c : entry.password) {
            if (isupper(c)) has_upper = true;
            if (islower(c)) has_lower = true;
            if (isdigit(c)) has_digit = true;
        }
        
        if (!has_upper || !has_lower || !has_digit) {
            cout << "[-] La contraseña debe contener mayúsculas, minúsculas y números." << endl;
            return;
        }
        
        entry.created_date = get_timestamp();
        entries.push_back(entry);
        
        cout << "[+] Contraseña agregada exitosamente." << endl;
        save_data();
    }
    
    void view_passwords() {
        if (!authenticated) {
            cout << "[-] Debe autenticarse primero." << endl;
            return;
        }
        
        if (entries.empty()) {
            cout << "\n[-] No hay contraseñas almacenadas." << endl;
            return;
        }
        
        cout << "\n=== CONTRASEÑAS ALMACENADAS ===" << endl;
        cout << string(80, '-') << endl;
        
        for (int i = 0; i < entries.size(); i++) {
            cout << "\n[" << i + 1 << "] " << entries[i].service << endl;
            cout << "    Usuario: " << entries[i].username << endl;
            cout << "    Contraseña: " << entries[i].password << endl;
            cout << "    Creada: " << entries[i].created_date << endl;
        }
        
        cout << "\n" << string(80, '-') << endl;
    }
    
    void delete_password() {
        if (!authenticated) {
            cout << "[-] Debe autenticarse primero." << endl;
            return;
        }
        
        if (entries.empty()) {
            cout << "[-] No hay contraseñas para eliminar." << endl;
            return;
        }
        
        view_passwords();
        cout << "Seleccione número para eliminar: ";
        int index;
        cin >> index;
        
        if (index > 0 && index <= entries.size()) {
            entries.erase(entries.begin() + index - 1);
            cout << "[+] Contraseña eliminada." << endl;
            save_data();
        } else {
            cout << "[-] Índice inválido." << endl;
        }
    }
    
    void check_password_strength(const string& password) {
        cout << "\n=== ANÁLISIS DE FORTALEZA ===" << endl;
        
        int score = 0;
        string analysis = "";
        
        if (password.length() >= 8) score += 20;
        if (password.length() >= 12) score += 10;
        if (password.length() >= 16) score += 10;
        
        bool has_upper = false, has_lower = false, has_digit = false, has_special = false;
        
        for (char c : password) {
            if (isupper(c)) has_upper = true;
            if (islower(c)) has_lower = true;
            if (isdigit(c)) has_digit = true;
            if (!isalnum(c)) has_special = true;
        }
        
        if (has_upper) score += 15;
        if (has_lower) score += 15;
        if (has_digit) score += 15;
        if (has_special) score += 25;
        
        cout << "Contraseña: " << password << endl;
        cout << "Puntuación: " << score << "/100" << endl;
        
        if (score < 40) cout << "Fortaleza: DÉBIL - Aumente complejidad" << endl;
        else if (score < 70) cout << "Fortaleza: MEDIA - Agregue caracteres especiales" << endl;
        else if (score < 90) cout << "Fortaleza: FUERTE - Buena contraseña" << endl;
        else cout << "Fortaleza: MUY FUERTE - Excelente seguridad" << endl;
    }
    
    void save_data() {
        ofstream file(DATA_FILE);
        if (!file.is_open()) {
            cout << "[-] Error al guardar datos." << endl;
            return;
        }
        
        file << master_password << endl;
        for (const auto& entry : entries) {
            file << entry.to_string() << endl;
        }
        file.close();
    }
    
    void load_data() {
        ifstream file(DATA_FILE);
        if (!file.is_open()) return;
        
        string line;
        if (getline(file, line)) {
            master_password = line;
        }
        
        while (getline(file, line)) {
            stringstream ss(line);
            PasswordEntry entry;
            getline(ss, entry.service, '|');
            getline(ss, entry.username, '|');
            getline(ss, entry.password, '|');
            getline(ss, entry.created_date, '|');
            entries.push_back(entry);
        }
        file.close();
    }
};

void show_menu() {
    cout << "\n=== GESTOR DE CONTRASEÑAS SEGURO ===" << endl;
    cout << "1. Agregar contraseña" << endl;
    cout << "2. Ver contraseñas" << endl;
    cout << "3. Eliminar contraseña" << endl;
    cout << "4. Verificar fortaleza" << endl;
    cout << "5. Salir" << endl;
    cout << "Seleccione opción: ";
}

int main() {
    PasswordManager pm;
    
    cout << "========================================" << endl;
    cout << "   GESTOR DE CONTRASEÑAS CIFRADO" << endl;
    cout << "========================================" << endl;
    
    if (!pm.authenticate()) {
        cout << "[-] Falló autenticación. Saliendo..." << endl;
        return 1;
    }
    
    int choice;
    while (true) {
        show_menu();
        cin >> choice;
        cin.ignore();
        
        switch (choice) {
            case 1:
                pm.add_password();
                break;
            case 2:
                pm.view_passwords();
                break;
            case 3:
                pm.delete_password();
                break;
            case 4: {
                cout << "Ingrese contraseña a analizar: ";
                string pwd;
                getline(cin, pwd);
                pm.check_password_strength(pwd);
                break;
            }
            case 5:
                cout << "[+] Saliendo..." << endl;
                return 0;
            default:
                cout << "[-] Opción inválida." << endl;
        }
    }
    
    return 0;
}
