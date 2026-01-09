usint DelayBetweenRequests = 2000; // Обов'язковий час очікування між запитами по протоколу

usint maxModuleOutputLength = 1500; // Максимальна довжина консолі модуля
String module_output = "";

usint amountOfWaitingTimes = 10; // Кількість спроб чекати по [waitingTime] мілісекунд
usint waitingTime = 10; // Час очікування 10 мілісекунд

usint requestPeriod = 10 * 1000; // N cекунд * 1000 мікросекунд
usint requestPeriodAccuracy = 999; // Часовий проміжок в мікросекундаах, поки можливий запит 
usint MaxRequestAccuracySize = 100; // Максимальна величина контрольної суми

char GoodRequest = '+'; // Символ позитивної відповіді на запит
char BadRequest = '-'; // Символ негатичної відповіді на запит

char GetSensorsRequest = '<'; // Символ запиту на отримання змінних сенсорів
char SetSensorsRequest = '>'; // Символ запиту на надсилання змінних сенсорів
usint normalSensorsRequestSize = 3; // Розмір правилного запиту на отримання показників сенсорів
// Вигляд запиту : 3 - кількість значень, Перша_вологість, Друга_вологість, Рівень_освітленості , Контрольна_сума

char GetSettingsRequest = '{'; // Символ запиту на отримання змінних налаштувать
char SetSettingsRequest = '}'; // Символ запиту на надсилання змінних налаштувать
usint normalSettingsRequestSize = 9; // Розмір правилного запиту на отримання налаштувань
// Вигляд запиту : 9 - кількість значень, growingTime, checkingPeriod, pompTime,
//                 pompInterval, groundDry, groundWet, lightDayDuration,
//                 nightDuration, dayLight, Контрольна_сума

char SwitchReleyRequest = '&'; // Символ запиту на зміну стану реле
char SwitchReleyForTimeRequest = '@'; // Символ запиту на зміну стану реле на певний час
char TurnOffAllReleysRequest = '#'; // Запит на вимкнення усіх реле

char RequestType; // Змінна для читання відповіді на запит

// Перевіряємо чи кількість символів у консолі не завелика
void CheckModuleOutput() {
  // Перевіряємо довжину рядка
  if (module_output.length() > maxModuleOutputLength) {
    // Пошук передостаннього входження підрядка </br></br>
    usint lastBreak = module_output.lastIndexOf("</br></br>");
    usint secondLastBreak = module_output.lastIndexOf("</br></br>", lastBreak - 1);

    // Якщо знайдено передостаннє входження, очищаємо рядок до цього моменту
    if (secondLastBreak != -1) {
      // Обрізаємо рядок (10 символів = довжина </br></br>)
      module_output = module_output.substring(secondLastBreak + 10);
    }
  }
}

// Додаємо текст в консоль
void AddModuleOutput(String newString) {
    // Додаємо новий текст до стрічки
    module_output += newString;

    CheckModuleOutput();
}

// Додаємо число в консоль
void AddModuleOutput(usint newString) {
    // Додаємо новий текст до стрічки
    module_output += String(newString);

    CheckModuleOutput();
}

// Функція безпечного читання, читання буде лише якщо є надіслані значення
sint SerialRead(String ReadValue, usint &ValueForReading) {

  // Якщо ім'я змінної не задано, кажемоп ро це
  if (ReadValue.length() == 0) { ReadValue = "NotSet"; }

  // Якщо доступні значення до читання
  if (Serial.available() > 0) {
    Serial.readBytes((char*)&ValueForReading, sizeof(ValueForReading));

    // Якщо значення від'ємне
    if (ValueForReading < 0) {
      AddModuleOutput("Read -> " + ReadValue + "(" + sizeof(ValueForReading) + ") : Is Less than ZERO</br>");

      return -1;
    }
    // Якщо значення нормальне
    else {
      AddModuleOutput("Read -> " + ReadValue + "(" + sizeof(ValueForReading) + ") : " + String(ValueForReading) + "</br>");

      return 1;
    } 
  }
  // Якщо немає значення до читання
  else {
    AddModuleOutput("Read -> " + ReadValue + "(" + sizeof(ValueForReading) + ") : Empty</br>");
    
    return 0; 
  } 
}

sint SerialRead(String ReadValue, char &ValueForReading) {

  // Якщо ім'я змінної не задано, кажемоп ро це
  if (ReadValue.length() == 0) { ReadValue = "NotSet"; }

  // Якщо доступні значення до читання
  if (Serial.available() > 0) {
    Serial.readBytes((char*)&ValueForReading, sizeof(ValueForReading));

    // Якщо значення від'ємне
    if (ValueForReading < 0) {
      AddModuleOutput("Read -> " + ReadValue + "(" + sizeof(ValueForReading) + ") : Is Less than ZERO</br>");

      return -1;
    }
    // Якщо значення нормальне
    else {
      AddModuleOutput("Read -> " + ReadValue + "(" + sizeof(ValueForReading) + ") : " + String(ValueForReading) + "</br>");

      return 1;
    } 
  }
  // Якщо немає значення до читання
  else {
    AddModuleOutput("Read -> " + ReadValue + "(" + sizeof(ValueForReading) + ") : Empty</br>");
    
    return 0; 
  } 
}

// Функції для безпечноого запису різних типів змінних
void SerialWrite(String WriteValue, usint &ValueForWritiing) {
  AddModuleOutput("Write -> " + WriteValue + "(" + sizeof(ValueForWritiing) + ") : " + String(ValueForWritiing) + "</br>");

  Serial.write((byte*)&ValueForWritiing, sizeof(ValueForWritiing));

  Serial.flush(); // Чекаємо закінчення надсилання усіх даних
}

void SerialWrite(String WriteValue, sint &ValueForWritiing) {
  AddModuleOutput("Write -> " + WriteValue + "(" + sizeof(ValueForWritiing) + ") : " + String(ValueForWritiing) + "</br>");

  Serial.write((byte*)&ValueForWritiing, sizeof(ValueForWritiing));

  Serial.flush(); // Чекаємо закінчення надсилання усіх даних
}

void SerialWrite(String WriteValue, char &ValueForWritiing) {
  AddModuleOutput("Write -> " + WriteValue + "(" + sizeof(ValueForWritiing) + ") : " + String(ValueForWritiing) + "</br>");

  Serial.write((byte*)&ValueForWritiing, sizeof(ValueForWritiing));
  
  Serial.flush(); // Чекаємо закінчення надсилання усіх даних
}

// Функція знаходження унікального значення послідовності переданих чисел
usint FindRequestAccuracy(usint value_1, usint value_2, usint value_3, usint value_4,
                          usint value_5, usint value_6, usint value_7, usint value_8, usint value_9) {

  usint result = value_1 + value_2 + value_3 + value_4 + value_5 + value_6 + value_7 + value_8 + value_9;

  while (result > MaxRequestAccuracySize) { result /= 3; }
  
  return result;
}

// Функція, що отримує довжину запиту, та порівнює його із правильним запитом
bool IsRightRequest(usint normalRequestSize) {
  if (Serial.available() == normalRequestSize) { return true; }

  return false;
}

//Функція, що перевіряє чи настав час, коли обидва модуля будуть перевіряти наявність запиту
bool IsRequestTime() {
  if (millis() % requestPeriod < requestPeriodAccuracy) { return true; }

  return false;
}

// Функція очікування правильної відповіді на запит
bool WaitNormalRequest(usint normalRequestSize) {
  usint waitingTimes = 0;

  // Поки /*підходяций час для запиту та*/ немає підходящого розміру запиту
  do {
    // Кажемо, що нормальної відповіді на запит ми не дочекалися
    if (waitingTimes > amountOfWaitingTimes) { return false; }
    
    delay(waitingTime); // Чекаємо [waitingTime] мікросекунд

    waitingTimes++;
  } while (/* IsRequestTime() && */!IsRightRequest(normalRequestSize) );
  return true; // Ми дочекалися правильної відповіді на запит
}

/*
// Функція створення запиту на отримання даних
int MakeGetRequest(int &value_1, int &value_2, int &value_3, int &value_4, int &value_5) {
  // Оголошення необхідних змінних
  int number_1InRequest, number_2InRequest, number_3InRequest, number_4InRequest, number_5InRequest;
  int amountOfNumbersInRequest;
  int requestAccuracy;
  int checkingRequestAccuracy;

  Serial.write(GetRequest); // Надсилаємо запит на отримання даних

  // WaitNormalRequest(numberOfValues + 2); // Очікуємо привильної відповіді на запит

  module_output += "WaitNormalRequest(numberOfValues + 2) : " + 
    String(WaitNormalRequest(numberOfValues + 2)) + "</br>";
  
  // Якщо запит був надісланий, то читаємо його
  amountOfNumbersInRequest = Serial.read(); // Кількість чисел у запиті

  // Числа, що передається в запиті
  number_1InRequest = Serial.read(); 
  number_2InRequest = Serial.read();
  number_3InRequest = Serial.read();
  number_4InRequest = Serial.read();
  number_5InRequest = Serial.read();
  
  requestAccuracy = Serial.read(); // Унікальне значення комбіації надісланих чисел

  // Розраховуємо унікальне значення отриманих чисел
  checkingRequestAccuracy = FindRequestAccuracy(number_1InRequest, number_2InRequest, 
                             number_3InRequest, number_4InRequest, number_5InRequest);

  module_output += String(number_1InRequest) + ',';
  module_output += String(number_2InRequest) + ',';
  module_output += String(number_3InRequest) + ',';
  module_output += String(number_4InRequest) + ',';
  module_output += String(number_5InRequest) + ',';
  module_output += String(requestAccuracy) + ',';
  module_output += String(checkingRequestAccuracy) + "</br>";

  // Якщо унікаль значення отримане з запиту та розраховане співпадають
  if (requestAccuracy == checkingRequestAccuracy) {
    // Записуємо отримані значення як істині та використовуємо їх в роботі коду
    value_1 = number_1InRequest;
    value_2 = number_2InRequest;
    value_3 = number_3InRequest;
    value_4 = number_4InRequest;
    value_5 = number_5InRequest;

    // Після успішної перевірки правильності відповіді,
    Serial.write(GoodRequest); // кажемо що ми її приняли

    Serial.flush(); // Чекаємо закінчення надсилання усіх даних

    module_output += "Get, Request finnished seccessfully</br>";

    return 1; // Запит успішно виконано
  }
  // Після не успішної перевірки правильності відповіді,
  Serial.write(BadRequest); // кажемо що ми її не приняли

  Serial.flush(); // Чекаємо закінчення надсилання усіх даних
  
  module_output += "Get, Request was not accepted</br>";

  return -1; // Відповідь на запит була пошкоджена
}
*/

// Функція створення запиту на отримання даних
sint getSensorsValues(usint &moistureLevel_1, usint &moistureLevel_2, usint &lightLevel) {
  // Оголошення необхідних змінних
  usint number_1InRequest = 0, number_2InRequest = 0, number_3InRequest = 0;
  usint amountOfNumbersInRequest = 0, requestAccuracy = 0, checkingRequestAccuracy = 0;

  SerialWrite("GetSensorsRequest", GetSensorsRequest); // Надсилаємо запит на отримання даних сенсорів

  // Очікуємо привильної відповіді на запит
  AddModuleOutput("WaitNormalRequest : " + String(WaitNormalRequest(sizeof(amountOfNumbersInRequest) + 
                                                                    sizeof(number_1InRequest) + 
                                                                    sizeof(number_2InRequest) + 
                                                                    sizeof(number_3InRequest) + 
                                                                    sizeof(requestAccuracy) )) + "</br>");
  
  // Якщо запит був надісланий, то читаємо його
  SerialRead("amountOfNumbersInRequest", amountOfNumbersInRequest); // Кількість чисел у запиті

  // Числа, що передається в запиті
  SerialRead("moistureLevel_1", number_1InRequest);
  SerialRead("moistureLevel_2", number_2InRequest);
  SerialRead("lightLevel", number_3InRequest);
  
  SerialRead("requestAccuracy", requestAccuracy); // Унікальне значення комбіації надісланих чисел

  // Розраховуємо унікальне значення отриманих чисел
  checkingRequestAccuracy = FindRequestAccuracy(number_1InRequest, number_2InRequest, number_3InRequest,
                                                0, 0, 0, 0, 0, 0);

  AddModuleOutput(" checkingRequestAccuracy = " + String(checkingRequestAccuracy) + "</br>");

  // Якщо унікаль значення отримане з запиту та розраховане співпадають
  if (requestAccuracy == checkingRequestAccuracy) {
    /*number_1InRequest >= 0 && number_2InRequest >= 0 && number_3InRequest >= 0*/
    // Записуємо отримані значення як істині та використовуємо їх в роботі коду
    moistureLevel_1 = number_1InRequest;
    moistureLevel_2 = number_2InRequest;
    lightLevel = number_3InRequest;

    // Після успішної перевірки правильності відповіді,
    SerialWrite("GoodRequest", GoodRequest); // кажемо що ми її приняли

    return 1; // Запит успішно виконано
  }
  // Після не успішної перевірки правильності відповіді,
  SerialWrite("BadRequest", BadRequest); // кажемо що ми її не приняли

  return -1; // Відповідь на запит була пошкоджена
}

// Функція створення запиту на отримання даних
sint getSettingsValues(usint &growingTime, usint &checkingPeriod, usint &pompTime, usint &pompInterval,
                       usint &groundDry, usint &groundWet, usint &lightDayDuration, usint &nightDuration, usint &dayLight) {

  // Оголошення необхідних змінних
  usint number_1InRequest = 0, number_2InRequest = 0, number_3InRequest = 0, number_4InRequest = 0, 
       number_5InRequest = 0, number_6InRequest = 0, number_7InRequest = 0, number_8InRequest = 0, number_9InRequest = 0;
  usint amountOfNumbersInRequest = 0, requestAccuracy = 0, checkingRequestAccuracy = 0;

  SerialWrite("GetSettingsRequest", GetSettingsRequest); // Надсилаємо запит на отримання даних сенсорів

  // Очікуємо привильної відповіді на запит
  AddModuleOutput("WaitNormalRequest : " + String(WaitNormalRequest(sizeof(amountOfNumbersInRequest) + 
                                                                    sizeof(number_1InRequest) + 
                                                                    sizeof(number_2InRequest) + 
                                                                    sizeof(number_3InRequest) + 
                                                                    sizeof(number_4InRequest) + 
                                                                    sizeof(number_5InRequest) + 
                                                                    sizeof(number_6InRequest) + 
                                                                    sizeof(number_7InRequest) + 
                                                                    sizeof(number_8InRequest) + 
                                                                    sizeof(number_9InRequest) + 
                                                                    sizeof(requestAccuracy) )) + "</br>");
  
  // Якщо запит був надісланий, то читаємо його
  SerialRead("amountOfNumbersInRequest", amountOfNumbersInRequest); // Кількість чисел у запиті

  // Числа, що передається в запиті
  SerialRead("growingTime", number_1InRequest);
  SerialRead("checkingPeriod", number_2InRequest); 
  SerialRead("pompTime", number_3InRequest); 
  SerialRead("pompInterval", number_4InRequest); 
  SerialRead("groundDry", number_5InRequest); 
  SerialRead("groundWet", number_6InRequest); 
  SerialRead("lightDayDuration", number_7InRequest); 
  SerialRead("nightDuration", number_8InRequest); 
  SerialRead("dayLight", number_9InRequest); 
  
  
  SerialRead("requestAccuracy", requestAccuracy); // Унікальне значення комбіації надісланих чисел

  // Розраховуємо унікальне значення отриманих чисел
  checkingRequestAccuracy = FindRequestAccuracy(number_1InRequest, number_2InRequest, number_3InRequest,
                                                number_4InRequest, number_5InRequest, number_6InRequest,
                                                number_7InRequest, number_8InRequest, number_9InRequest);

  /*
  AddModuleOutput("numbersInRequest = " + String(amountOfNumbersInRequest) + ',');
  AddModuleOutput("growingTime = " + String(number_1InRequest) + ',');
  AddModuleOutput(" checkingPeriod = " + String(number_2InRequest) + ',');
  AddModuleOutput(" pompTime = " + String(number_3InRequest) + ',');
  AddModuleOutput("pompInterval = " + String(number_4InRequest) + ',');
  AddModuleOutput(" groundDry = " + String(number_5InRequest) + ',');
  AddModuleOutput(" groundWet = " + String(number_6InRequest) + ',');
  AddModuleOutput("lightDayDuration = " + String(number_7InRequest) + ',');
  AddModuleOutput(" nightDuration = " + String(number_8InRequest) + ',');
  AddModuleOutput(" dayLight = " + String(number_9InRequest) + ',');
  AddModuleOutput(" requestAccuracy = " + String(requestAccuracy) + ',');
  */
  AddModuleOutput(" checkingRequestAccuracy = " + String(checkingRequestAccuracy) + "</br>");

  // Якщо унікаль значення отримане з запиту та розраховане співпадають
  if (requestAccuracy == checkingRequestAccuracy) {
      /*number_1InRequest >= 0 && number_2InRequest >= 0 && number_3InRequest >= 0 &&
      number_4InRequest >= 0 && number_5InRequest >= 0 && number_6InRequest >= 0 &&
      number_7InRequest >= 0 && number_8InRequest >= 0 && number_9InRequest >= 0 */

    // Записуємо отримані значення як істині та використовуємо їх в роботі коду
    growingTime = number_1InRequest;
    checkingPeriod = number_2InRequest;
    pompTime = number_3InRequest;
    pompInterval = number_4InRequest;
    groundDry = number_5InRequest;     
    groundWet = number_6InRequest;     
    lightDayDuration = number_7InRequest;     
    nightDuration = number_8InRequest;
    dayLight = number_9InRequest;

    // Після успішної перевірки правильності відповіді,
    SerialWrite("GoodRequest", GoodRequest); // кажемо що ми її приняли

    return 1; // Запит успішно виконано
  }
  // Після не успішної перевірки правильності відповіді,
  SerialWrite("BadRequest", BadRequest); // кажемо що ми її не приняли

  return -1; // Відповідь на запит була пошкоджена
}


sint setSettingsValues(usint growingTime, usint checkingPeriod, usint pompTime, usint pompInterval,
                        usint groundDry, usint groundWet, usint lightDayDuration, usint nightDuration, usint dayLight) {

  // Розраховуємо контрольну сумму передаваємих значень
  usint requestAccuracy = FindRequestAccuracy(growingTime, checkingPeriod, pompTime, pompInterval,
                                              groundDry, groundWet, lightDayDuration, nightDuration, dayLight);

  SerialWrite("SetSettingsRequest", SetSettingsRequest); // Надсилаємо запит на зміну значень

  delay(100); // Чекаємо 100 мікросекунд
  
  SerialWrite("normalSettingsRequestSize", normalSettingsRequestSize); // Надсилаємо кількість чисел у запиті

  // Надсилаємо числа що мають бути зміненими
  SerialWrite("growingTime", growingTime);
  SerialWrite("checkingPeriod", checkingPeriod);
  SerialWrite("pompTime", pompTime);
  SerialWrite("pompInterval", pompInterval);
  SerialWrite("groundDry", groundDry);
  SerialWrite("groundWet", groundWet);
  SerialWrite("lightDayDuration", lightDayDuration);
  SerialWrite("nightDuration", nightDuration);
  SerialWrite("dayLight", dayLight);

  SerialWrite("requestAccuracy", requestAccuracy); // Надсилаємо унікальне значення комбінації чесел

  AddModuleOutput("WaitNormalRequest : " + String(WaitNormalRequest( sizeof(RequestType) )) + "</br>"); // Чекаємо відповіді статусу прийому запиту

  SerialRead("RequestType", RequestType); // Читаємо відповідь на запит

  if (RequestType == GoodRequest) { return 1; }
  else if (RequestType == BadRequest) { return -1; }
  
  return 0;
}

// Функція зміни стану реле за номером
sint SwitchReley(usint ReleyNumber) {
  SerialWrite("SwitchReleyRequest", SwitchReleyRequest); // Надсилаємо запит на зміну значеня одного із реле
  SerialWrite("ReleyNumber", ReleyNumber); // Надсилаємо номер реле

  AddModuleOutput("WaitNormalRequest : " + String(WaitNormalRequest( sizeof(RequestType) )) + "</br>"); // Чекаємо відповіді статусу прийому запиту

  SerialRead("RequestType", RequestType); // Читаємо відповідь на запит

  AddModuleOutput("</br>");

  if (RequestType == GoodRequest) { return 1; }
  return -1;
}

// Функція зміни стану реле за номером та на певний час
sint SwitchReley(usint ReleyNumber, usint ReleyTimeOne, usint ReleyTimeTwo) {
  SerialWrite("SwitchReleyForTimeRequest", SwitchReleyForTimeRequest); // Надсилаємо запит на зміну значеня одного із реле
  SerialWrite("ReleyNumber", ReleyNumber); // Надсилаємо номер реле

  if (ReleyNumber == 1) { SerialWrite("ReleyTimeOne", ReleyTimeOne); } // Надсилаємо час зміну стану першого реле
  else if (ReleyNumber == 2) { SerialWrite("ReleyTimeTwo", ReleyTimeTwo); } // Надсилаємо час зміну стану другого реле

  AddModuleOutput("WaitNormalRequest : " + String(WaitNormalRequest( sizeof(RequestType) )) + "</br>"); // Чекаємо відповіді статусу прийому запиту

  SerialRead("RequestType", RequestType); // Читаємо відповідь на запит

  AddModuleOutput("</br>");

  if (RequestType == GoodRequest) { return 1; }
  return -1;
}

// Функція, що вимикає усі реле
bool TurnOffAllReleys() {
  SerialWrite("TurnOffAllReleysRequest", TurnOffAllReleysRequest); // Надсилаємо запит на вимкнення усіх реле

  AddModuleOutput("WaitNormalRequest : " + String(WaitNormalRequest( sizeof(RequestType) )) + "</br>"); // Чекаємо відповіді статусу прийому запиту

  SerialRead("RequestType", RequestType); // Читаємо відповідь на запит

  AddModuleOutput("</br>");

  if (RequestType == GoodRequest) { return true; }
  return false;
}
/*
// Функція виконання запиту на зміну значень
int MakeSetRequest(int value_1, int value_2, int value_3, int value_4, int value_5) {
  // Оголошуємо необхідні змінні
  int amountOfNumbersInRequest = numberOfValues;
  int requestAccuracy = FindRequestAccuracy(value_1, value_2, value_3, value_4, value_5);

  Serial.write(SetRequest); // Надсилаємо запит на зміну значень

  delay(100); // Чекаємо 100 мікросекунд
  
  Serial.write(amountOfNumbersInRequest); // Надсилаємо кількість чисел у запиті

  // Надсилаємо числа що мають бути зміненими
  Serial.write(value_1);
  Serial.write(value_2);
  Serial.write(value_3);
  Serial.write(value_4);
  Serial.write(value_5);

  Serial.write(requestAccuracy); // Надсилаємо унікальне значення комбінації чесел
  
  Serial.flush(); // Чекаємо закінчення надсилання усіх даних
  
  delay(100); // Чекаємо отримання відповіді на запит

  WaitNormalRequest(1); // Чекаємо відповіді статусу прийому запиту

  RequestType = Serial.read(); // Читаємо відповідь на запит

  if (RequestType == GoodRequest) {
     module_output += "Set, Request finnished seccessfully</br>";

     return 1;
  }
  else if (RequestType == BadRequest) {
     module_output += "Set, Request was not accepted</br>";

     return -1;
  }
  module_output += "Set, Request was not answered</br>";

    return 0;
}
*/
