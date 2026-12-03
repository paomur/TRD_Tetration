string int_to_roman(int num) {
    // ВАЖНО: Массив должен быть отсортирован по убыванию!
    // Субтрактивные пары добавлены как отдельные элементы.
    static const vector<pair<int, string>> roman_values = {
        {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"},
        {100, "C"}, {90, "XC"}, {50, "L"}, {40, "XL"},
        {10, "X"}, {9, "IX"}, {5, "V"}, {4, "IV"}, {1, "I"}
    };

    string result = "";
    // Жадный алгоритм: берем самый большой номинал, пока можем
    for (const auto& [value, symbol] : roman_values) {
        while (num >= value) {
            result += symbol;
            num -= value;
        }
    }
    return result;
}

inline int roman_char_value(char c) {
    switch (c) {
        case 'I': return 1;
        case 'V': return 5;
        case 'X': return 10;
        case 'L': return 50;
        case 'C': return 100;
        case 'D': return 500;
        case 'M': return 1000;
        default: return 0;
    }
}

int roman_to_int(const string& s) {
    int sum = 0;
    int n = s.length();
    
    for (int i = 0; i < n; i++) {
        int current_val = roman_char_value(s[i]);
        
        // Если это не последний символ и следующий символ больше текущего
        if (i + 1 < n && current_val < roman_char_value(s[i + 1])) {
            sum -= current_val; // Субтрактивное правило
        } else {
            sum += current_val; // Аддитивное правило
        }
    }
    return sum;
}

bool is_valid_roman(const string& s) {
    // Регулярка для проверки валидности римского числа (от 1 до 3999)
    // ^ - начало строки, $ - конец строки.
    regex pattern("^M{0,3}(CM|CD|D?C{0,3})(XC|XL|L?X{0,3})(IX|IV|V?I{0,3})$");
    
    // Пустая строка тоже подойдет под регулярку, но римляне не знали нуля, 
    // так что пустую строку отсекаем руками.
    if (s.empty()) return false; 
    
    return regex_match(s, pattern);
}