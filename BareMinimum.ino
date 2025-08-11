#include <Keypad.h>
#include <LiquidCrystal.h>

const byte ROWS = 4;
const byte COLS = 4;
// Khởi tạo bàn phím ma trận 4x4
char keys[ROWS][COLS] = {
  {'1', '2', '3', '+'},
  {'4', '5', '6', '-'},
  {'7', '8', '9', '*'},
  {'D', '0', '#', '/'}
};

byte rowPins[ROWS] = {A1, A2, A3, A4};  
byte colPins[COLS] = {8, 9, 10, 11};    
Keypad kpd = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);
// Khởi tạo màn hình LCD sử dụng thư viện LiquidCrystal
const int rs = 2, en = 3, d4 = 4, d5 = 5, d6 = 6, d7 = 7;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
// Biến lưu trữ dữ liệu
String input = "";        
String displayExpression = ""; 
bool isResult = false;    
unsigned long lastDPress = 0;  // Thời gian lần cuối phím D được nhấn
const unsigned long doublePressDelay = 500; // Khoảng thời gian để xác định nhấn nhanh hai lần (miligiây)
bool decimalPointEntered = false; // Kiểm tra xem đã nhập dấu thập phân chưa
bool canBeNegative = true; // Cho phép nhập số âm ở đầu hoặc sau phép toán

const int MAX_TOKENS = 10;
float numbers[MAX_TOKENS];
char operators[MAX_TOKENS];
int numCount = 0;
int opCount = 0;

void setup() {
  lcd.begin(16, 2);
  lcd.setCursor(3, 0);
  lcd.print("Calculator");
  delay(1000);
  lcd.clear();
  Serial.begin(9600);
}

void loop() {
  char key = kpd.getKey();

  if (key) {
    Serial.print("Key pressed: ");
    Serial.println(key);

    if (key >= '0' && key <= '9') {  
      if (isResult) {
        resetCalculator();
        isResult = false;
      }
      input += key;
      displayExpression += key;
      canBeNegative = false; 
      updateLCD();
    } 
    else if (key == '+' || key == '*' || key == '/') {  
      isResult = false;
      handleOperator(key);
      decimalPointEntered = false; 
      canBeNegative = true; 
    }
    else if (key == '-') {
      // Xử lý phím "-" đặc biệt - có thể là phép trừ hoặc dấu âm
      if (canBeNegative && (input.length() == 0)) {
        // Dùng làm dấu âm cho số hiện tại
        input += '-';
        displayExpression += '-';
        updateLCD();
      } else {
        handleOperator('-');
        decimalPointEntered = false;
        canBeNegative = true; 
      }
    }
    else if (key == '#') {  
      computeResult();
    } 
    else if (key == 'D') {  
      unsigned long currentTime = millis();
      // Kiểm tra xem phím D đã được nhấn gần đây chưa
      if (currentTime - lastDPress <= doublePressDelay) {
        // Nhấn nhanh 2 lần - xóa phép tính
        resetCalculator();
        Serial.println("Double press D - Reset calculator");
      } else {
        // Nhấn 1 lần - thêm dấu thập phân
        if (!decimalPointEntered && input.length() > 0) {
          input += '.';
          displayExpression += '.';
          decimalPointEntered = true;
          updateLCD();
          Serial.println("Decimal point added");
        }
      }
      lastDPress = currentTime;
    }
  }
}

int getPrecedence(char op) {
  if (op == '*' || op == '/')
    return 2;
  if (op == '+' || op == '-')
    return 1;
  return 0;
}

void handleOperator(char op) {
  if (input.length() > 0) {
    numbers[numCount++] = input.toFloat();
    operators[opCount++] = op;

    input = "";
    displayExpression += " ";
    displayExpression += op;
    displayExpression += " ";
    updateLCD();
  } else if (opCount > 0) {
    operators[opCount-1] = op;
    displayExpression = displayExpression.substring(0, displayExpression.length() - 2);
    displayExpression += op;
    displayExpression += " ";
    updateLCD();
  }
}

void computeResult() {
  if (input.length() > 0 || (input.length() == 1 && input[0] == '-')) {
    if (input.length() > 0) {
      numbers[numCount++] = input.toFloat();
    }

    String fullExpression = displayExpression;

    // Thực hiện phép nhân và chia trước
    for (int i = 0; i < opCount; i++) {
      if (operators[i] == '*' || operators[i] == '/') {
        if (operators[i] == '*') {
          numbers[i] = numbers[i] * numbers[i+1];
        } else if (operators[i] == '/') {
          if (numbers[i+1] != 0) {
            numbers[i] = numbers[i] / numbers[i+1];
          } else {
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Math Error");
            Serial.println("Math Error: Division by Zero");
            delay(2000);
            resetCalculator();
            return;
          }
        }
        for (int j = i+1; j < numCount-1; j++) {
          numbers[j] = numbers[j+1];
        }
        for (int j = i; j < opCount-1; j++) {
          operators[j] = operators[j+1];
        }

        numCount--;
        opCount--;
        i--; 
      }
    }

    // Thực hiện phép cộng và trừ
    float result = numbers[0];
    for (int i = 0; i < opCount; i++) {
      if (operators[i] == '+') {
        result += numbers[i+1];
      } else if (operators[i] == '-') {
        result -= numbers[i+1];
      }
    }

    // Định dạng kết quả hiển thị
    String resultStr;
    if (result == (int)result) {
      resultStr = String((int)result);
    } else {
      resultStr = String(result, 6); 

      // Loại bỏ số 0 thừa ở cuối
      while (resultStr.endsWith("0")) {
        resultStr = resultStr.substring(0, resultStr.length() - 1);
      }
      if (resultStr.endsWith(".")) {
        resultStr = resultStr.substring(0, resultStr.length() - 1);
      }
    }

    // Hiển thị kết quả
    lcd.clear();
    lcd.setCursor(0, 0);

    String displayExpr = fullExpression;
    if (displayExpr.length() > 16) {
      displayExpr = displayExpr.substring(displayExpr.length() - 16);
    }
    lcd.print(displayExpr);

    lcd.setCursor(0, 1);
    lcd.print("= " + resultStr);
    Serial.print("Result: ");
    Serial.println(resultStr);

    // Cập nhật trạng thái
    displayExpression = resultStr;
    input = resultStr;
    numCount = 0;
    opCount = 0;
    isResult = true;
    
    // Kiểm tra nếu kết quả là số âm hoặc số thập phân
    decimalPointEntered = (resultStr.indexOf('.') != -1);
    canBeNegative = false; 
  }
}

void resetCalculator() {
  lcd.clear();
  lcd.setCursor(3, 0);
  lcd.print("Calculator");
  delay(1000);
  lcd.clear();
  input = "";
  displayExpression = "";
  numCount = 0;
  opCount = 0;
  isResult = false;
  decimalPointEntered = false;
  canBeNegative = true;
  updateLCD();
}

void updateLCD() {
  lcd.clear();

  if (displayExpression.length() > 16) {
    String firstLine = displayExpression.substring(displayExpression.length() - 16);
    lcd.setCursor(0, 0);
    lcd.print(firstLine);
  } else {
    lcd.setCursor(0, 0);
    lcd.print(displayExpression);
  }

  if (!isResult && input.length() > 0) {
    String lastPart = displayExpression.substring(displayExpression.length() - input.length());
    if (lastPart != input) {
      lcd.setCursor(0, 1);
      lcd.print(input);
    }
  }
}