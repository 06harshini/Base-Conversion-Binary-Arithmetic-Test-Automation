#include <bits/stdc++.h>
using namespace std;

//global variable for length
int len = 32; 

// padding to desired length
string padding (string a, int length, char ch){

    if ((int)a.length() >= length) {
        return a;
    }

    return string(length - a.length(), ch) + a;
}

// removes unwanted whitespace characters
void trim_string (string &s){

    while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) {
        s.erase(0,1);
    }

    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r' || s.back() == '\n')) {
        s.pop_back();
    }
}

// trims preceding zeroes
static string trim_zeroes (const string &s){

    size_t p = s.find_first_not_of('0');
    if (p == string::npos) {
        return string("0");
    }
    return s.substr(p);
}

// true if the string has every character as zero
static bool is_zeroString (const string &s){

    for (char c: s){
        if (c != '0') {
            return false;
        }
    }

    return true;
}


//checks if a is less than b
bool isLess (string a, string b){

    int length = max((int)a.length(), (int)b.length());
    a = padding(a, length, '0');
    b = padding(b, length, '0');

    for (int i = 0; i < length; i++){
        if (a[i] < b[i]) {
            return true;
        }
        if (a[i] > b[i]) {
            return false;
        }
    }
    return false;
}

//checks the length of input string
bool isValidBinaryForWidth (const string &s, int bit_width){

    if (s.empty()) {
        return false;
    }

    if ((int)s.size() > bit_width) {
        return false;
    }

    for (char c: s) if (c != '0' && c != '1') {
        return false;
    }

    return true;
}

string add (string a, string b){

    int length = max((int)a.length(), (int)b.length());
    a = padding(a, length, '0');
    b = padding(b, length, '0');

    string result = "";
    int carry = 0;

    for (int i = length-1; i >= 0; i--){
        int value_a = a[i] - '0';
        int value_b = b[i] - '0';
        int sum = value_a + value_b + carry;
        result += char(sum % 2 + int('0'));
        carry = sum/2;
    }
    if (carry > 0) {
        result += '1';
    }

    reverse(result.begin(), result.end());
    return result;
}

string convert_1_complement(string a){

    string result = a;
    for (char &ch : result){
        if (ch == '0'){
            ch = '1';
        }
        else if (ch == '1'){
            ch = '0';
        }
    }
    
    return result;
}

string convert_2_complement(string a){

    string result = convert_1_complement(a);
    string padded_1 = string (a.length() - 1, '0') + "1";

    result = add (result, padded_1);
    if (result.length() > a.length()) {
        result.erase(0, 1);
    }

    return result;
}

string sub (string a, string b){

    string b_negative = convert_2_complement(b);
    string result = add(a, b_negative);

    if (result.length() > a.length()) {
        result.erase(0, 1);
    }

    return result;
}

string mul (string a, string b){

    int a_length = a.length();
    int b_length = b.length();
    int length_result = a.length() + b.length();
    string result(length_result, '0');

    for (int i = b_length - 1; i >= 0; i--){
        if (b[i] == '1'){
            string shift_a = a + string (b_length -1 -i, '0');
            shift_a = padding (shift_a, length_result, '0');
            result = add (result, shift_a);
        }
    }

    result = trim_zeroes(result);
    return result;
}

vector<string> division (string a, string b){

    a = trim_zeroes(a);
    b = trim_zeroes(b);

    if (is_zeroString(b)) {
        throw invalid_argument("division by zero");
    }
    if (is_zeroString(a)) {
        return vector<string>{string("0"), string("0")};
    }
    if (isLess(a, b)) {
        return vector<string>{string("0"), a};
    }

    int n = (int)a.size();
    string quotient(n, '0');
    string remainder = "0";

    for (int i = 0; i < n; ++i){
        
        if (remainder == "0") {
            remainder = string(1, a[i]);
        }
        else {
            remainder.push_back(a[i]);
        }
        remainder = trim_zeroes(remainder);

        
        if (!isLess(remainder, b)){
            int length = max((int)remainder.length(), (int)b.length());
            string a_padded = padding(remainder, length, '0');
            string b_padded = padding(b, length, '0');
            string diff = sub(a_padded, b_padded); 
            diff = trim_zeroes(diff);
            remainder = diff;
            quotient[i] = '1';
        } else {
            quotient[i] = '0';
        }
    }

    quotient = trim_zeroes(quotient);
    remainder = trim_zeroes(remainder);
    if (quotient.empty()){
        quotient = "0";
    }
    if (remainder.empty()) {
        remainder = "0";
    }
    return vector<string>{quotient, remainder};
}

//pads it to the nearest power of 2 (for proper bit representation)
string pad_to_nearest(string a, char ch) {

    if (a == "0") {
        return string (1, '0');
    }
    int len_a = a.length();
    int next_pow = 1;

    while (next_pow < len_a) {
        next_pow <<= 1;
    }

    return padding(a, next_pow, ch);
}

//valid representation by checking digits and the length of the bits
bool validRepresentation(string str, int bw) {
    
    for (int i = 0; i < (int)str.length(); i++){
        char ch = str[i];
        if (ch != '0' && ch != '1') {
            return false;
        }
    }
    if ((int)str.length() > bw) {
        return false;
    }
    return true;
}

// UNSIGNED
string un_signed_add (string a, string b, int bw){
    a = padding(a, bw, '0');
    b = padding(b, bw, '0');
    string result = add(a, b);
    if ((int)result.length() > bw) {
        throw overflow_error("Overflow");
    }
    return padding(result, bw, '0');
}

string un_signed_sub (string a, string b, int bw){
    a = padding(a, bw, '0');
    b = padding(b, bw, '0');
    if (isLess(a, b)) {
        throw underflow_error("Underflow");
    }
    string result = sub(a, b);
    return padding(result, bw, '0');
}

string un_signed_mul(string a, string b){
    string result = mul(a, b);
    result = pad_to_nearest(result, '0'); 
    return result;
}

vector<string> un_signed_div(string a, string b){
    
    a = trim_zeroes(a);
    b = trim_zeroes(b);
    if (is_zeroString(b)) {
        throw invalid_argument("division by zero");
    }
    vector<string> tmp = division(a, b);
    vector<string> result(2);
    result[0] = pad_to_nearest(tmp[0], '0');
    result[1] = pad_to_nearest(tmp[1], '0');
    return result;
}

// SIGN AND MAGNITUDE
string signed_add (string a, string b, int bw){
    
    if (!validRepresentation(a, bw) || !validRepresentation(b, bw)){
        throw invalid_argument("Invalid representation for signed_add");
    }

    char a_sign = a[0];
    char b_sign = b[0];
    string a_mag = a.substr(1);
    string b_mag = b.substr(1);
    a_mag = padding(a_mag, bw-1, '0');
    b_mag = padding(b_mag, bw-1, '0');

    string result;
    if (a_sign == b_sign){
        result = un_signed_add(a_mag, b_mag, bw-1);
        result = padding(result, bw-1, '0');
        result = string(1, a_sign) + result;
    } else {
        if (isLess(a_mag, b_mag)){
            result = un_signed_sub(b_mag, a_mag, bw-1);
            result = padding(result, bw-1, '0');
            result = string(1, b_sign) + result;
        } else {
            result = un_signed_sub(a_mag, b_mag, bw-1);
            result = padding(result, bw-1, '0');
            result = string(1, a_sign) + result;
        }
    }
    return result;
}

string signed_sub (string a, string b, int bw){

    if (!validRepresentation(a, bw) || !validRepresentation(b, bw))
        throw invalid_argument("Invalid representation for signed_sub");
    
    if (b[0] == '0') {
        b[0] = '1';
    } 
    else {
        b[0] = '0';
    }
    return signed_add(a, b, bw);
}

string signed_mul(string a, string b){
    if (a.empty() || b.empty()) throw invalid_argument("Invalid args to signed_mul");

    char a_sign = a[0];
    char b_sign = b[0];

    string a_mag = a.substr(1);
    string b_mag = b.substr(1);

    string result_mag = mul(a_mag, b_mag);
    result_mag = pad_to_nearest(result_mag, '0');
    char sign = (a_sign == b_sign) ? '0' : '1';

    return string(1, sign) + result_mag;
}

vector<string> signed_div(string a, string b, int bw){
    
    if (!validRepresentation(a, bw) || !validRepresentation(b, bw))
        throw invalid_argument("Invalid representation for signed_div");
    char a_sign = a[0], b_sign = b[0];
    string a_mag = a.substr(1), b_mag = b.substr(1);
    a_mag = padding(a_mag, bw-1, '0');
    b_mag = padding(b_mag, bw-1, '0');

    if (is_zeroString(b_mag)) throw invalid_argument("division by zero");

    if (is_zeroString(a_mag)) {
        vector<string> result(2);
        result[0] = string(bw, '0');
        result[1] = string(1, b_sign) + b_mag;
        return result;
    }

    vector<string> tmp = division(a_mag, b_mag);
    char sign_q = (a_sign == b_sign) ? '0' : '1';
    char sign_r = a_sign;

    tmp[0] = string(1, sign_q) + tmp[0];
    tmp[1] = string(1, sign_r) + tmp[1];
    return tmp;
}


// ONE'S COMPLEMENT
string ones_complement_add (string a, string b, int bw){

    if (!validRepresentation(a, bw) || !validRepresentation(b, bw))
        throw invalid_argument("Invalid representation for ones_complement_add");

    a = padding(a, bw, a[0]);
    b = padding(b, bw, b[0]);
    string result = add(a, b);

    if ((int)result.length() > bw){
        result.erase(0, 1);
        result = add(result, string(bw-1, '0') + "1");
    }

    if ((a[0] == b[0]) && (a[0] != result[0])){
        throw overflow_error("Overflow");
    }

    return result;
}

string ones_complement_sub (string a, string b, int bw){

    if (!validRepresentation(a, bw) || !validRepresentation(b, bw))
        throw invalid_argument("Invalid representation for ones_complement_sub");

    b = convert_1_complement(b);
    return ones_complement_add(a, b, bw);
}

string ones_complement_mul(string a, string b, int bw){

    if (!validRepresentation(a, bw) || !validRepresentation(b, bw))
        throw invalid_argument("Invalid representation for ones_complement_mul");

    char a_sign = a[0], b_sign = b[0];
    
    if (a_sign == '1') {
        a = convert_1_complement(a);
    }
    if (b_sign == '1') {
        b = convert_1_complement(b);
    }
    string result = mul(a, b);
    result = pad_to_nearest(result, '0');

    if (a_sign != b_sign) {
        result = convert_1_complement(result);
    }

    return result;
}

vector<string> ones_complement_div(string a, string b, int bw){

    if (!validRepresentation(a, bw) || !validRepresentation(b, bw))
        throw invalid_argument("Invalid representation for ones_complement_div");

    char a_sign = a[0], b_sign = b[0];
    if (a_sign == '1') {
        a = convert_1_complement(a);
    }
    if (b_sign == '1') {
        b = convert_1_complement(b);
    }
    if (is_zeroString(b)) {
        throw invalid_argument("division by zero");
    }

    vector<string> res = division(a, b);

    if (a_sign != b_sign) {
        res[0] = convert_1_complement(res[0]);
    }
    if (a_sign == '1') {
        res[1] = convert_1_complement(res[1]);
    }

    return res;
}

//TWO'S COMPLEMENT
string twos_complement_add (string a, string b, int bw){
    if (!validRepresentation(a, bw) || !validRepresentation(b, bw))
        throw invalid_argument("Invalid representation for twos_complement_add");

    a = padding(a, bw, a[0]);
    b = padding(b, bw, b[0]);

    string result = add(a, b);
    if ((int)result.length() > bw) {
        result.erase(0, 1);
    }
    if ((a[0] == b[0]) && (result[0] != a[0])) {
        throw overflow_error("Overflow");
    }
    return result;
}

string twos_complement_sub (string a, string b, int bw){

    if (!validRepresentation(a, bw) || !validRepresentation(b, bw))
        throw invalid_argument("Invalid representation for twos_complement_sub");

    b = convert_2_complement(b);
    return twos_complement_add(a, b, bw);
}

string twos_complement_mul(string a, string b, int bw){

    if (!validRepresentation(a, bw) || !validRepresentation(b, bw))
        throw invalid_argument("Invalid representation for twos_complement_mul");

    char a_sign = a[0], b_sign = b[0];

    if (a_sign == '1') {
        a = convert_2_complement(a);
    }
    if (b_sign == '1') {
        b = convert_2_complement(b);
    }
    string result = mul(a, b);
    result = pad_to_nearest(result, '0');

    if (a_sign != b_sign) {
        result = convert_2_complement(result);
    }
    return result;
}

vector<string> twos_complement_div(string a, string b, int bw){

    if (!validRepresentation(a, bw) || !validRepresentation(b, bw))
        throw invalid_argument("Invalid representation for twos_complement_div");

    char a_sign = a[0], b_sign = b[0];

    if (a_sign == '1') {
        a = convert_2_complement(a);
    }
    if (b_sign == '1') {
        b = convert_2_complement(b);
    }
    if (is_zeroString(b)) {
        throw invalid_argument("division by zero");
    }

    vector<string> res = division(a, b);

    if (a_sign != b_sign) {
        res[0] = convert_2_complement(res[0]);
    }
    if (a_sign == '1') {
        res[1] = convert_2_complement(res[1]);
    }

    return res;
}

vector<int> stringtoArray (string n){

    vector<int> result;

    for (int i = 0; i < (int)n.length(); i++){
        char c = n[i];

        if (isdigit(c)) {
            result.push_back(c-'0');
        }
        else if (isalpha(c)){
            c = toupper(c);
            int value = c - 'A' + 10;
            if (value >= 10 && value <= 19) {
                result.push_back(value);
            }
            else { 
                result.clear(); break; 
            }
        }
        else { 
            result.clear(); break; 
        }
    }
    return result;
}

bool validateInput (vector<int> n, int b1, int b2){

    if (b1 < 2 || b1 > 20 || b2 < 2 || b2 > 20){
        return false;
    }
    for (int i = 0; i < (int)n.size(); i++){
        if (n[i] >= b1) {
            return false;
        }
    }
    return true;
}

long long toDecimal_frac(const vector<int> &n, int b1){
    long long result = 0;
    for (int d : n){
        if (d >= b1) return LLONG_MIN;
        if (result > (LLONG_MAX - d) / b1) return LLONG_MIN;
        result = result * b1 + d;
    }
    return result;
}

double toDecimal_frac_safe(const vector<int> &n, int b1){
    double result = 0.0;
    double denominator = b1;
    for (int d : n){
        if (d >= b1) return NAN;
        result += double(d) / denominator;
        denominator *= b1;
    }
    return result;
}

string whole_tobase2 (long long number, int b2){

    if (number == 0) return "0";
    bool neg = false; //to check if the value is less than 0

    if (number < 0) { neg = true; number = -number; }

    vector<int> values;

    while (number != 0){
        values.push_back(number % b2);
        number = number / b2;
    }
    string result = "";

    for (int i = 0; i < (int)values.size(); i++){
        if (values[i] >= 0 && values[i] < 10) 
            result += char(values[i] + '0');
        else 
            result += char((values[i] - 10) + 'A');
    }

    reverse(result.begin(), result.end());

    if (neg) 
        result = "-" + result;

    return result;
}

string frac_tobase2 (double number, int b2){

    if (number <= 0.0) 
        return "0";

    vector<int> values;
    int max_digits = 10; 
    double x = number;

    while (max_digits-- && x > 0.0){
        int digit = int(x * b2 + 1e-12);
        values.push_back(digit);
        x = x * b2 - digit;
    }

    if (values.empty()) 
        return "0";
    string result = "";

    for (int d : values){
        if (d >= 0 && d < 10) 
            result += char(d + '0');
        else 
            result += char((d - 10) + 'A');
    }

    return result;
}


int choose_rep_binary(){
    int choice;
    cout << "Choose the binary representation: (1-4)" << endl;
    cout << "1. Unsigned\n2. Signed Magnitude\n3. One's Complement\n4. Two's Complement" << endl;
    cout << "Enter choice: ";
    cin >> choice;
    return choice;
}

string convertBase(string number, int b1, int b2, bool interactive_mode) {
    if (b1 < 2 || b1 > 20 || b2 < 2 || b2 > 20) 
        return string("Invalid base.");

    bool isNegative = false;
    if (number.empty()) 
        return string("Invalid number input.");

    trim_string(number);
    if (number.empty()) 
        return string("Invalid number input.");

    if (number[0] == '-') { 
        isNegative = true; number.erase(0,1); 
    }
    if (number[0] == '+') {
        number.erase(0,1); 
    }

    string wholePart = "", fracPart = "";
    bool beforeDot = true;

    for (char ch : number){
        if (ch == '.') { 
            beforeDot = false; continue; 
        }
        if (beforeDot) 
            wholePart.push_back(ch); 
        else 
            fracPart.push_back(ch);
    }

    if (wholePart.empty() && fracPart.empty()) 
        return string("Invalid number input.");

    vector<int> wholePart_d = stringtoArray(wholePart);
    vector<int> fracPart_d = stringtoArray(fracPart);

    if ((wholePart.size() > 0 && wholePart_d.empty()) || (fracPart.size() > 0 && fracPart_d.empty()))
        return string("Invalid characters in number.");

    if (!validateInput(wholePart_d, b1, b2) || !validateInput(fracPart_d, b1, b2))
        return string("Invalid input digits for given base.");

    long long decimalWhole = toDecimal_frac(wholePart_d, b1);
    if (decimalWhole == LLONG_MIN) 
        return string("Error: integer part too large.");
    
    double decimalFrac = toDecimal_frac_safe(fracPart_d, b1);
    if (fracPart.size() > 0 && isnan(decimalFrac)) 
        return string("Error: invalid fractional part.");

    string convertedWhole = whole_tobase2(decimalWhole, b2);
    string convertedFrac = frac_tobase2(decimalFrac, b2);

    string finalResult = convertedWhole;
    if (!(convertedFrac == "0" || convertedFrac.empty())) 
        finalResult += "." + convertedFrac;

    if (isNegative){

        if (b2 != 2 || !interactive_mode) finalResult = string("-") + finalResult;
        else {
            
            int rep_out = choose_rep_binary();
            if (rep_out == 2){
                
                finalResult = string(1, '1') + convertedWhole;
            } else if (rep_out == 3){
                finalResult = convert_1_complement(convertedWhole);
            } else if (rep_out == 4){
                finalResult = convert_2_complement(convertedWhole);
            } else {
                finalResult = string("-") + finalResult;
            }
        }
    }

    return finalResult;
}

void module1_interactive(){
    cout << "Module 1: Base Conversion (Interactive)" << endl;
    string number; int b1,b2;
    cout << "Enter number: "; cin >> number;
    cout << "Enter base of input (2-20): "; cin >> b1;
    cout << "Enter base to convert to (2-20): "; cin >> b2;
    string res = convertBase(number, b1, b2, true);
    cout << "Converted: " << res << "" << endl;
}

void module2_interactive(){
    cout << "Module 2: Binary Arithmetic (Interactive)" << endl;
    string num1, num2, rep, op;
    int bw;
    cout << "Enter num1 (binary string): "; cin >> num1;
    cout << "Enter num2 (binary string): "; cin >> num2;
    cout << "Representation (unsigned / signed_magnitude / ones_complement / twos_complement): Enter the values "; cin >> rep;
    cout << "Operation (add / sub / mul / div): Enter the operation "; cin >> op;
    cout << "Bit width (<=32 recommended): "; cin >> bw;
    trim_string(num1); trim_string(num2);

    try {
        
        if (rep == "unsigned"){
            if (!isValidBinaryForWidth(num1, bw) || !isValidBinaryForWidth(num2, bw))
                throw invalid_argument("Invalid binary input for given bit width.");

            if (op == "add") cout << "Result: " << un_signed_add(num1, num2, bw) << "" << endl;

            else if (op == "sub") cout << "Result: " << un_signed_sub(num1, num2, bw) << "" << endl;

            else if (op == "mul") cout << "Result: " << un_signed_mul(num1, num2) << "" << endl;

            else if (op == "div") {
                vector<string> r = un_signed_div(num1, num2);
                cout << "Quotient: " << r[0] << " Remainder: " << r[1] << "" << endl;
            } 
            else cout << "Unknown op" << endl;

        }
        else if (rep == "signed_magnitude"){

            if (!isValidBinaryForWidth(num1, bw) || !isValidBinaryForWidth(num2, bw))
                throw invalid_argument("Invalid signed input for given bit width.");

            if (op == "add") 
                cout << "Result: " << signed_add(num1, num2, bw) << "" << endl;
            else if (op == "sub") 
                cout << "Result: " << signed_sub(num1, num2, bw) << "" << endl;
            else if (op == "mul") 
                cout << "Result: " << signed_mul(num1, num2) << "" << endl;
            else if (op == "div") {
                vector<string> r = signed_div(num1, num2, bw);
                cout << "Quotient: " << r[0] << " Remainder: " << r[1] << "" << endl;
            } else cout << "Unknown op" << endl;
        }
        else if (rep == "ones_complement"){

            if (!isValidBinaryForWidth(num1, bw) || !isValidBinaryForWidth(num2, bw))
                throw invalid_argument("Invalid ones' complement input for given bit width.");

            if (op == "add") 
                cout << "Result: " << ones_complement_add(num1, num2, bw) << "" << endl;
            else if (op == "sub") 
                cout << "Result: " << ones_complement_sub(num1, num2, bw) << "" << endl;
            else if (op == "mul") 
                cout << "Result: " << ones_complement_mul(num1, num2, bw) << "" << endl;
            else if (op == "div") {
                vector<string> r = ones_complement_div(num1, num2, bw);
                cout << "Quotient: " << r[0] << " Remainder: " << r[1] << "" << endl;
            } else cout << "Unknown op" << endl;
        }
        else if (rep == "twos_complement"){

            if (!isValidBinaryForWidth(num1, bw) || !isValidBinaryForWidth(num2, bw))
                throw invalid_argument("Invalid two's complement input for given bit width.");

            if (op == "add") 
                cout << "Result: " << twos_complement_add(num1, num2, bw) << "" << endl;
            else if (op == "sub") 
                cout << "Result: " << twos_complement_sub(num1, num2, bw) << "" << endl;
            else if (op == "mul") 
                cout << "Result: " << twos_complement_mul(num1, num2, bw) << "" << endl;
            else if (op == "div") {
                vector<string> r = twos_complement_div(num1, num2, bw);
                cout << "Quotient: " << r[0] << " Remainder: " << r[1] << "" << endl;
            } else cout << "Unknown op" << endl;
        }
        else cout << "Unknown representation" << endl;
    } catch (overflow_error &e) {
        cout << "Overflow: " << e.what() << "" << endl;
    } catch (underflow_error &e) {
        cout << "Underflow: " << e.what() << "" << endl;
    } catch (invalid_argument &e) {
        cout << "Error: " << e.what() << "" << endl;
    } catch (exception &e) {
        cout << "Error: " << e.what() << "" << endl;
    }
}

vector<string> splitCSVLineRaw(const string &line) {

    vector<string> tokens;
    string token;
    for (size_t i = 0; i < line.size(); ++i){
        char c = line[i];
        if (c == ',') { 
            tokens.push_back(token); token.clear(); 
        }
        else token.push_back(c);
    }
    tokens.push_back(token);
    for (auto &t : tokens) 
        trim_string(t);
    return tokens;
}

void module3_csv(){

    cout << "Module 3: CSV Automation" << endl;
    
    ifstream in_base("base_conversion_input.csv");
    ofstream out_base("base_conversion_output.csv");
    if (!in_base.is_open()){
        cout << "Error: base_conversion_input.csv not found. Create sample file and retry." << endl;
    } else {
        out_base << "number,base_1,base_2,output1,output2,match,error" << endl;

        string line;

        getline(in_base, line);

        while (getline(in_base, line)){
            if (line.length() == 0) 
                continue;
            vector<string> tokens = splitCSVLineRaw(line);
            if ((int)tokens.size() < 3) 
                continue;
            string number = tokens[0]; trim_string(number);

            int base1 = atoi(tokens[1].c_str()); //ascii to integer
            int base2 = atoi(tokens[2].c_str()); //ascii to integer

            string output1 = ""; string output2 = ""; string error = ""; bool match = false;

            try {
                output1 = convertBase(number, base1, base2, false);

                if (output1.rfind("Invalid", 0) == 0 || output1.rfind("Error", 0) == 0){
                    error = output1;
                    output1 = ""; output2 = "";

                } 
                else {
                    output2 = convertBase(output1, base2, base1, false);
                    if (output2.rfind("Invalid", 0) == 0 || output2.rfind("Error", 0) == 0){
                        error = output2;
                    } 
                    else {
                        bool isFrac = (number.find('.') != string::npos);
                        if (!isFrac){
                            match = (number == output2);
                        } 
                        else {
                            double orig = atof(number.c_str());
                            double roundtrip = atof(output2.c_str());
                            double diff = fabs(orig - roundtrip);
                            match = (diff <= 1e-6);
                        }
                    }
                }
            } catch (exception &e){
                error = e.what();
            }

            out_base << number << "," << base1 << "," << base2 << "," << output1 << "," << output2 << "," << (match ? "True" : "False") << "," << error << "" << endl;
        }
        in_base.close(); out_base.close();
        cout << "Wrote base_conversion_output.csv" << endl;
    }

    
    ifstream in_bin("binary_arithmetic_input.csv");
    ofstream out_bin("binary_arithmetic_output.csv");
    if (!in_bin.is_open()){
        cout << "Error: binary_arithmetic_input.csv not found. Create sample file and retry." << endl;
    } else {
        out_bin << "num1,num2,representation,operation,bit_width,result,overflow,error" << endl;
        string line;
        getline(in_bin, line); 
        while (getline(in_bin, line)){
            if (line.length() == 0) continue;
            vector<string> tokens = splitCSVLineRaw(line);
            if ((int)tokens.size() < 5) continue;
            string num1 = tokens[0]; trim_string(num1);
            string num2 = tokens[1]; trim_string(num2);
            string rep = tokens[2]; trim_string(rep);
            string op = tokens[3]; trim_string(op);
            int bw = atoi(tokens[4].c_str());
            string result = ""; string error = ""; string overflow_flag = "False";

            try {
                if (rep == "unsigned"){
                    if (!isValidBinaryForWidth(num1, bw) || !isValidBinaryForWidth(num2, bw)) throw invalid_argument("Invalid binary input or width");
                    if (op == "add") result = un_signed_add(num1, num2, bw);
                    else if (op == "sub") result = un_signed_sub(num1, num2, bw);
                    else if (op == "mul") result = un_signed_mul(num1, num2);
                    else if (op == "div") { vector<string> r = un_signed_div(num1, num2); result = string("Q:") + r[0] + string(" R:") + r[1]; }
                    else error = "Unknown operation";
                }
                else if (rep == "signed_magnitude"){
                    if (!isValidBinaryForWidth(num1, bw) || !isValidBinaryForWidth(num2, bw)) throw invalid_argument("Invalid signed magnitude input or width");
                    if (op == "add") result = signed_add(num1, num2, bw);
                    else if (op == "sub") result = signed_sub(num1, num2, bw);
                    else if (op == "mul") result = signed_mul(num1, num2);
                    else if (op == "div") { vector<string> r = signed_div(num1, num2, bw); result = string("Q:") + r[0] + string(" R:") + r[1]; }
                    else error = "Unknown operation";
                }
                else if (rep == "ones_complement"){
                    if (!isValidBinaryForWidth(num1, bw) || !isValidBinaryForWidth(num2, bw)) throw invalid_argument("Invalid ones' complement input or width");
                    if (op == "add") result = ones_complement_add(num1, num2, bw);
                    else if (op == "sub") result = ones_complement_sub(num1, num2, bw);
                    else if (op == "mul") result = ones_complement_mul(num1, num2, bw);
                    else if (op == "div") { vector<string> r = ones_complement_div(num1, num2, bw); result = string("Q:") + r[0] + string(" R:") + r[1]; }
                    else error = "Unknown operation";
                }
                else if (rep == "twos_complement"){
                    if (!isValidBinaryForWidth(num1, bw) || !isValidBinaryForWidth(num2, bw)) throw invalid_argument("Invalid two's complement input or width");
                    if (op == "add") result = twos_complement_add(num1, num2, bw);
                    else if (op == "sub") result = twos_complement_sub(num1, num2, bw);
                    else if (op == "mul") result = twos_complement_mul(num1, num2, bw);
                    else if (op == "div") { vector<string> r = twos_complement_div(num1, num2, bw); result = string("Q:") + r[0] + string(" R:") + r[1]; }
                    else error = "Unknown operation";
                }
                else error = "Unknown representation";
            } catch (overflow_error &e){
                overflow_flag = "True"; error = string("Overflow: ") + e.what();
            } catch (underflow_error &e){
                overflow_flag = "True"; error = string("Underflow: ") + e.what();
            } catch (invalid_argument &e){
                error = e.what();
            } catch (exception &e){
                error = e.what();
            }

            out_bin << num1 << "," << num2 << "," << rep << "," << op << "," << bw << "," << result << "," << overflow_flag << "," << error << "" << endl;
        }
        in_bin.close(); out_bin.close();
        cout << "Wrote binary_arithmetic_output.csv" << endl;
    }
}

int main(){
    while (true){
        cout << "Digital Logic Design Simulator" << endl;
        cout << "1. Module 1 - Base Conversion - Module 1" << endl;
        cout << "2. Module 2 - Binary Operations - Module 2" << endl;
        cout << "3. Module 3 - CSV-Based Testing Automation - Module 3" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter choice: ";
        int choice; cin >> choice;
        if (choice == 1) module1_interactive();
        else if (choice == 2) module2_interactive();
        else if (choice == 3) module3_csv();
        else if (choice == 4) { cout << "Exiting." << endl; break; }
        else cout << "Invalid choice. Try again." << endl;
    }
    return 0;
}
