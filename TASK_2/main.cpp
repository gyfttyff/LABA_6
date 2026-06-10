#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;


const unsigned char substitution_table[256] = {
    0x63,0x7c,0x77,0x7b,0xf2,0x6b,0x6f,0xc5,0x30,0x01,0x67,0x2b,0xfe,0xd7,0xab,0x76,
    0xca,0x82,0xc9,0x7d,0xfa,0x59,0x47,0xf0,0xad,0xd4,0xa2,0xaf,0x9c,0xa4,0x72,0xc0,
    0xb7,0xfd,0x93,0x26,0x36,0x3f,0xf7,0xcc,0x34,0xa5,0xe5,0xf1,0x71,0xd8,0x31,0x15,
    0x04,0xc7,0x23,0xc3,0x18,0x96,0x05,0x9a,0x07,0x12,0x80,0xe2,0xeb,0x27,0xb2,0x75,
    0x09,0x83,0x2c,0x1a,0x1b,0x6e,0x5a,0xa0,0x52,0x3b,0xd6,0xb3,0x29,0xe3,0x2f,0x84,
    0x53,0xd1,0x00,0xed,0x20,0xfc,0xb1,0x5b,0x6a,0xcb,0xbe,0x39,0x4a,0x4c,0x58,0xcf,
    0xd0,0xef,0xaa,0xfb,0x43,0x4d,0x33,0x85,0x45,0xf9,0x02,0x7f,0x50,0x3c,0x9f,0xa8,
    0x51,0xa3,0x40,0x8f,0x92,0x9d,0x38,0xf5,0xbc,0xb6,0xda,0x21,0x10,0xff,0xf3,0xd2,
    0xcd,0x0c,0x13,0xec,0x5f,0x97,0x44,0x17,0xc4,0xa7,0x7e,0x3d,0x64,0x5d,0x19,0x73,
    0x60,0x81,0x4f,0xdc,0x22,0x2a,0x90,0x88,0x46,0xee,0xb8,0x14,0xde,0x5e,0x0b,0xdb,
    0xe0,0x32,0x3a,0x0a,0x49,0x06,0x24,0x5c,0xc2,0xd3,0xac,0x62,0x91,0x95,0xe4,0x79,
    0xe7,0xc8,0x37,0x6d,0x8d,0xd5,0x4e,0xa9,0x6c,0x56,0xf4,0xea,0x65,0x7a,0xae,0x08,
    0xba,0x78,0x25,0x2e,0x1c,0xa6,0xb4,0xc6,0xe8,0xdd,0x74,0x1f,0x4b,0xbd,0x8b,0x8a,
    0x70,0x3e,0xb5,0x66,0x48,0x03,0xf6,0x0e,0x61,0x35,0x57,0xb9,0x86,0xc1,0x1d,0x9e,
    0xe1,0xf8,0x98,0x11,0x69,0xd9,0x8e,0x94,0x9b,0x1e,0x87,0xe9,0xce,0x55,0x28,0xdf,
    0x8c,0xa1,0x89,0x0d,0xbf,0xe6,0x42,0x68,0x41,0x99,0x2d,0x0f,0xb0,0x54,0xbb,0x16
};

const unsigned char reverse_substitution_table[256] = {
    0x52,0x09,0x6a,0xd5,0x30,0x36,0xa5,0x38,0xbf,0x40,0xa3,0x9e,0x81,0xf3,0xd7,0xfb,
    0x7c,0xe3,0x39,0x82,0x9b,0x2f,0xff,0x87,0x34,0x8e,0x43,0x44,0xc4,0xde,0xe9,0xcb,
    0x54,0x7b,0x94,0x32,0xa6,0xc2,0x23,0x3d,0xee,0x4c,0x95,0x0b,0x42,0xfa,0xc3,0x4e,
    0x08,0x2e,0xa1,0x66,0x28,0xd9,0x24,0xb2,0x76,0x5b,0xa2,0x49,0x6d,0x8b,0xd1,0x25,
    0x72,0xf8,0xf6,0x64,0x86,0x68,0x98,0x16,0xd4,0xa4,0x5c,0xcc,0x5d,0x65,0xb6,0x92,
    0x6c,0x70,0x48,0x50,0xfd,0xed,0xb9,0xda,0x5e,0x15,0x46,0x57,0xa7,0x8d,0x9d,0x84,
    0x90,0xd8,0xab,0x00,0x8c,0xbc,0xd3,0x0a,0xf7,0xe4,0x58,0x05,0xb8,0xb3,0x45,0x06,
    0xd0,0x2c,0x1e,0x8f,0xca,0x3f,0x0f,0x02,0xc1,0xaf,0xbd,0x03,0x01,0x13,0x8a,0x6b,
    0x3a,0x91,0x11,0x41,0x4f,0x67,0xdc,0xea,0x97,0xf2,0xcf,0xce,0xf0,0xb4,0xe6,0x73,
    0x96,0xac,0x74,0x22,0xe7,0xad,0x35,0x85,0xe2,0xf9,0x37,0xe8,0x1c,0x75,0xdf,0x6e,
    0x47,0xf1,0x1a,0x71,0x1d,0x29,0xc5,0x89,0x6f,0xb7,0x62,0x0e,0xaa,0x18,0xbe,0x1b,
    0xfc,0x56,0x3e,0x4b,0xc6,0xd2,0x79,0x20,0x9a,0xdb,0xc0,0xfe,0x78,0xcd,0x5a,0xf4,
    0x1f,0xdd,0xa8,0x33,0x88,0x07,0xc7,0x31,0xb1,0x12,0x10,0x59,0x27,0x80,0xec,0x5f,
    0x60,0x51,0x7f,0xa9,0x19,0xb5,0x4a,0x0d,0x2d,0xe5,0x7a,0x9f,0x93,0xc9,0x9c,0xef,
    0xa0,0xe0,0x3b,0x4d,0xae,0x2a,0xf5,0xb0,0xc8,0xeb,0xbb,0x3c,0x83,0x53,0x99,0x61,
    0x17,0x2b,0x04,0x7e,0xba,0x77,0xd6,0x26,0xe1,0x69,0x14,0x63,0x55,0x21,0x0c,0x7d
};

// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ВЫВОДА


void displayHexData(const unsigned char* data, int length) {
    for (int idx = 0; idx < length; idx++) {
        cout << hex << setw(2) << setfill('0') << (int)data[idx] << " ";
    }
    cout << dec << endl;
}

void displayMatrix(const unsigned char mtx[4][4], const string& title) {
    cout << title << ":" << endl;
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            cout << hex << setw(2) << setfill('0') << (int)mtx[row][col] << " ";
        }
        cout << endl;
    }
    cout << dec;
}

void showAllRoundKeys(unsigned char round_keys[11][4][4]) {
    cout << "\n=== СГЕНЕРИРОВАННЫЕ РАУНДОВЫЕ КЛЮЧИ ===" << endl;
    for (int rnd = 0; rnd <= 10; rnd++) {
        cout << "Ключ раунда " << rnd << ": ";
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                cout << hex << setw(2) << setfill('0') << (int)round_keys[rnd][i][j];
            }
        }
        cout << dec << endl;
    }
}

// ГЕНЕРАЦИЯ СЛУЧАЙНЫХ ДАННЫХ

void createRandomKey(unsigned char* key) {
    srand(time(NULL));
    for (int idx = 0; idx < 16; idx++) {
        key[idx] = rand() % 256;
    }
}

void createRandomIV(unsigned char* iv) {
    srand(time(NULL) + 1); // Немного другой seed
    for (int idx = 0; idx < 16; idx++) {
        iv[idx] = rand() % 256;
    }
}

// ОПЕРАЦИИ В ПОЛЕ ГАЛУА

unsigned char multiplyInGF(unsigned char val1, unsigned char val2) {
    unsigned char result = 0;
    while (val2 > 0) {
        if (val2 % 2 == 1)
            result = result ^ val1;
        if (val1 >= 128)
            val1 = (val1 << 1) ^ 27;
        else
            val1 = val1 << 1;
        val2 = val2 / 2;
    }
    return result;
}

// ПРЕОБРАЗОВАНИЯ СОСТОЯНИЯ (STATE)


void applySubBytes(unsigned char state[4][4]) {
    for (int row = 0; row < 4; row++)
        for (int col = 0; col < 4; col++)
            state[row][col] = substitution_table[state[row][col]];
}

void applyInvSubBytes(unsigned char state[4][4]) {
    for (int row = 0; row < 4; row++)
        for (int col = 0; col < 4; col++)
            state[row][col] = reverse_substitution_table[state[row][col]];
}

void applyShiftRows(unsigned char state[4][4]) {
    unsigned char tmp;
    
    // Строка 1: сдвиг влево на 1
    tmp = state[1][0];
    state[1][0] = state[1][1];
    state[1][1] = state[1][2];
    state[1][2] = state[1][3];
    state[1][3] = tmp;
    
    // Строка 2: сдвиг влево на 2
    tmp = state[2][0];
    state[2][0] = state[2][2];
    state[2][2] = tmp;
    tmp = state[2][1];
    state[2][1] = state[2][3];
    state[2][3] = tmp;
    
    // Строка 3: сдвиг влево на 3
    tmp = state[3][3];
    state[3][3] = state[3][2];
    state[3][2] = state[3][1];
    state[3][1] = state[3][0];
    state[3][0] = tmp;
}

void applyInvShiftRows(unsigned char state[4][4]) {
    unsigned char tmp;
    
    // Обратный сдвиг строки 1
    tmp = state[1][3];
    state[1][3] = state[1][2];
    state[1][2] = state[1][1];
    state[1][1] = state[1][0];
    state[1][0] = tmp;
    
    // Обратный сдвиг строки 2
    tmp = state[2][0];
    state[2][0] = state[2][2];
    state[2][2] = tmp;
    tmp = state[2][1];
    state[2][1] = state[2][3];
    state[2][3] = tmp;
    
    // Обратный сдвиг строки 3
    tmp = state[3][0];
    state[3][0] = state[3][1];
    state[3][1] = state[3][2];
    state[3][2] = state[3][3];
    state[3][3] = tmp;
}

void applyMixColumns(unsigned char state[4][4]) {
    unsigned char col[4];
    for (int c = 0; c < 4; c++) {
        col[0] = state[0][c];
        col[1] = state[1][c];
        col[2] = state[2][c];
        col[3] = state[3][c];
        
        state[0][c] = multiplyInGF(0x02, col[0]) ^ multiplyInGF(0x03, col[1]) ^ col[2] ^ col[3];
        state[1][c] = col[0] ^ multiplyInGF(0x02, col[1]) ^ multiplyInGF(0x03, col[2]) ^ col[3];
        state[2][c] = col[0] ^ col[1] ^ multiplyInGF(0x02, col[2]) ^ multiplyInGF(0x03, col[3]);
        state[3][c] = multiplyInGF(0x03, col[0]) ^ col[1] ^ col[2] ^ multiplyInGF(0x02, col[3]);
    }
}

void applyInvMixColumns(unsigned char state[4][4]) {
    unsigned char col[4];
    for (int c = 0; c < 4; c++) {
        col[0] = state[0][c];
        col[1] = state[1][c];
        col[2] = state[2][c];
        col[3] = state[3][c];
        
        state[0][c] = multiplyInGF(0x0e, col[0]) ^ multiplyInGF(0x0b, col[1]) ^ multiplyInGF(0x0d, col[2]) ^ multiplyInGF(0x09, col[3]);
        state[1][c] = multiplyInGF(0x09, col[0]) ^ multiplyInGF(0x0e, col[1]) ^ multiplyInGF(0x0b, col[2]) ^ multiplyInGF(0x0d, col[3]);
        state[2][c] = multiplyInGF(0x0d, col[0]) ^ multiplyInGF(0x09, col[1]) ^ multiplyInGF(0x0e, col[2]) ^ multiplyInGF(0x0b, col[3]);
        state[3][c] = multiplyInGF(0x0b, col[0]) ^ multiplyInGF(0x0d, col[1]) ^ multiplyInGF(0x09, col[2]) ^ multiplyInGF(0x0e, col[3]);
    }
}

void applyAddRoundKey(unsigned char state[4][4], unsigned char key[4][4]) {
    for (int row = 0; row < 4; row++)
        for (int col = 0; col < 4; col++)
            state[row][col] ^= key[row][col];
}

// РАСШИРЕНИЕ КЛЮЧА (KEY EXPANSION)

const unsigned char round_constants[10] = { 0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80,0x1b,0x36 };

void expandMasterKey(unsigned char* master_key, unsigned char round_keys[11][4][4]) {
    // Копируем мастер-ключ как первый раундовый ключ
    for (int row = 0; row < 4; row++)
        for (int col = 0; col < 4; col++)
            round_keys[0][row][col] = master_key[row * 4 + col];
    
    // Генерируем остальные 10 раундовых ключей
    for (int round = 1; round <= 10; round++) {
        unsigned char temp[4];
        for (int i = 0; i < 4; i++)
            temp[i] = round_keys[round - 1][i][3];
        
        // RotWord - циклический сдвиг
        unsigned char t = temp[0];
        temp[0] = temp[1];
        temp[1] = temp[2];
        temp[2] = temp[3];
        temp[3] = t;
        
        // SubWord - применение S-box
        for (int i = 0; i < 4; i++)
            temp[i] = substitution_table[temp[i]];
        
        // XOR с константой раунда
        temp[0] ^= round_constants[round - 1];
        
        // Генерация первого столбца
        for (int row = 0; row < 4; row++)
            round_keys[round][row][0] = round_keys[round - 1][row][0] ^ temp[row];
        
        // Генерация остальных столбцов
        for (int col = 1; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                round_keys[round][row][col] = round_keys[round][row][col - 1] ^ round_keys[round - 1][row][col];
            }
        }
    }
}

// ШИФРОВАНИЕ БЛОКА (16 БАЙТ)

void encryptBlock(unsigned char state[4][4], unsigned char round_keys[11][4][4], bool showDetails = false) {
    static int blockCounter = 0;
    
    if (showDetails) {
        cout << "\n--- БЛОК #" << blockCounter++ << " ---" << endl;
    }
    
    // Начальное добавление ключа
    applyAddRoundKey(state, round_keys[0]);
    if (showDetails) displayMatrix(state, "  После AddRoundKey 0");
    
    // Раунды 1-9
    for (int rnd = 1; rnd <= 9; rnd++) {
        applySubBytes(state);
        if (showDetails) displayMatrix(state, "  После SubBytes " + to_string(rnd));
        
        applyShiftRows(state);
        if (showDetails) displayMatrix(state, "  После ShiftRows " + to_string(rnd));
        
        applyMixColumns(state);
        if (showDetails) displayMatrix(state, "  После MixColumns " + to_string(rnd));
        
        applyAddRoundKey(state, round_keys[rnd]);
        if (showDetails) displayMatrix(state, "  После AddRoundKey " + to_string(rnd));
    }
    
    // Финальный раунд (без MixColumns)
    applySubBytes(state);
    if (showDetails) displayMatrix(state, "  После SubBytes (финал)");
    
    applyShiftRows(state);
    if (showDetails) displayMatrix(state, "  После ShiftRows (финал)");
    
    applyAddRoundKey(state, round_keys[10]);
    if (showDetails) displayMatrix(state, "  После AddRoundKey (финал)");
}

void decryptBlock(unsigned char state[4][4], unsigned char round_keys[11][4][4]) {
    applyAddRoundKey(state, round_keys[10]);
    
    for (int rnd = 9; rnd >= 1; rnd--) {
        applyInvShiftRows(state);
        applyInvSubBytes(state);
        applyAddRoundKey(state, round_keys[rnd]);
        applyInvMixColumns(state);
    }
    
    applyInvShiftRows(state);
    applyInvSubBytes(state);
    applyAddRoundKey(state, round_keys[0]);
}

// РЕЖИМ CFB (ШИФРОВАНИЕ И РАСШИФРОВАНИЕ)

void encryptCFB(const vector<unsigned char>& inputText,
                vector<unsigned char>& outputCipher,
                unsigned char* key,
                unsigned char* iv) {
    
    unsigned char round_keys[11][4][4];
    expandMasterKey(key, round_keys);
    
    // Выводим все раундовые ключи
    showAllRoundKeys(round_keys);
    
    // Выводим IV
    cout << "\n=== ВЕКТОР ИНИЦИАЛИЗАЦИИ (IV) ===" << endl;
    displayHexData(iv, 16);
    
    outputCipher.clear();
    
    // Добавляем IV в начало шифротекста
    for (int idx = 0; idx < 16; idx++)
        outputCipher.push_back(iv[idx]);
    
    unsigned char feedback[16];
    for (int idx = 0; idx < 16; idx++)
        feedback[idx] = iv[idx];
    
    int blockIdx = 0;
    for (size_t block = 0; block < inputText.size(); block += 16) {
        unsigned char state[4][4];
        
        cout << "\n[ОБРАБОТКА БЛОКА " << blockIdx++ << "]" << endl;
        cout << "Feedback до шифрования: ";
        displayHexData(feedback, 16);
        
        // Преобразуем feedback в матрицу 4x4
        for (int idx = 0; idx < 16; idx++)
            state[idx / 4][idx % 4] = feedback[idx];
        
        cout << "State до шифрования:" << endl;
        displayMatrix(state, "  State");
        
        // Шифруем блок
        encryptBlock(state, round_keys, true);
        
        cout << "State после шифрования:" << endl;
        displayMatrix(state, "  State");
        
        // XOR с открытым текстом
        for (int idx = 0; idx < 16 && block + idx < inputText.size(); idx++) {
            unsigned char encrypted_byte = state[idx / 4][idx % 4];
            outputCipher.push_back(encrypted_byte ^ inputText[block + idx]);
            feedback[idx] = outputCipher.back();
        }
        
        cout << "Шифротекст блока: ";
        for (size_t idx = outputCipher.size() - (block + 16 < inputText.size() ? 16 : inputText.size() % 16);
             idx < outputCipher.size(); idx++) {
            cout << hex << setw(2) << setfill('0') << (int)outputCipher[idx];
        }
        cout << dec << endl;
    }
}

void decryptCFB(const vector<unsigned char>& cipherText,
                vector<unsigned char>& outputText,
                unsigned char* key) {
    
    outputText.clear();
    
    if (cipherText.size() < 16)
        return;
    
    unsigned char round_keys[11][4][4];
    expandMasterKey(key, round_keys);
    
    // Извлекаем IV из начала шифротекста
    unsigned char iv[16];
    for (int idx = 0; idx < 16; idx++)
        iv[idx] = cipherText[idx];
    
    unsigned char feedback[16];
    for (int idx = 0; idx < 16; idx++)
        feedback[idx] = iv[idx];
    
    // Расшифровываем блоки
    for (size_t block = 16; block < cipherText.size(); block += 16) {
        unsigned char state[4][4];
        
        for (int idx = 0; idx < 16; idx++)
            state[idx / 4][idx % 4] = feedback[idx];
        
        encryptBlock(state, round_keys, false);
        
        for (int idx = 0; idx < 16 && block + idx < cipherText.size(); idx++) {
            outputText.push_back(state[idx / 4][idx % 4] ^ cipherText[block + idx]);
            feedback[idx] = cipherText[block + idx];
        }
    }
}

// КОНВЕРТАЦИЯ СТРОКА <-> БАЙТЫ

void convertStringToBytes(const string& str, vector<unsigned char>& bytes) {
    bytes.clear();
    for (size_t idx = 0; idx < str.length(); idx++)
        bytes.push_back((unsigned char)str[idx]);
}

void convertBytesToString(const vector<unsigned char>& bytes, string& str) {
    str.clear();
    for (size_t idx = 0; idx < bytes.size(); idx++)
        str += (char)bytes[idx];
}

// ГЛАВНАЯ ФУНКЦИЯ

int main() {
    setlocale(LC_ALL, "Russian");
    
    cout << "AES-128 CFB ШИФРОВАНИЕ/ДЕШИФРОВАНИЕ" << endl;
    
    // Генерация случайного ключа
    unsigned char encryptionKey[16];
    createRandomKey(encryptionKey);
    
    cout << "\n[1] СГЕНЕРИРОВАННЫЙ КЛЮЧ:" << endl;
    displayHexData(encryptionKey, 16);
    
    // Ввод текста
    cout << "\n[2] ТЕКСТ ДЛЯ ШИФРОВАНИЯ:" << endl;
    string originalText;
    getline(cin, originalText);
    
    // Конвертация в байты
    vector<unsigned char> plainText;
    convertStringToBytes(originalText, plainText);
    
    // Генерация случайного IV
    unsigned char initializationVector[16];
    createRandomIV(initializationVector);
    
    cout << "\n[3] СГЕНЕРИРОВАННЫЙ ВЕКТОР ИНИЦИАЛИЗАЦИИ (IV):" << endl;
    displayHexData(initializationVector, 16);
    
    // Шифрование
    vector<unsigned char> cipherText;
    encryptCFB(plainText, cipherText, encryptionKey, initializationVector);
    
    // Вывод полного шифротекста
    cout << "[4] ПОЛНЫЙ ШИФРОТЕКСТ" << endl;
    cout << "Размер: " << cipherText.size() << " байт" << endl;
    cout << "Данные: ";
    for (size_t idx = 0; idx < cipherText.size(); idx++) {
        cout << hex << setw(2) << setfill('0') << (int)cipherText[idx];
        if ((idx + 1) % 32 == 0 && idx + 1 < cipherText.size()) 
            cout << endl << "        ";
    }
    cout << dec << endl;
    
    // Расшифрование
    vector<unsigned char> decryptedText;
    decryptCFB(cipherText, decryptedText, encryptionKey);
    
    string resultText;
    convertBytesToString(decryptedText, resultText);
    
    // Вывод результата
    cout << "[5] РЕЗУЛЬТАТ РАСШИФРОВАНИЯ" << endl;
    cout << "Расшифрованный текст: " << resultText << endl;
    
    // Проверка
    if (resultText == originalText) {
        cout << "\n[OK] ШИФРОВАНИЕ И РАСШИФРОВАНИЕ ПРОШЛИ УСПЕШНО!" << endl;
    } else {
        cout << "\n[ERROR] ТЕКСТ НЕ СОВПАДАЕТ!" << endl;
    }
    
    return 0;
}