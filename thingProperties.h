#include <ArduinoIoTCloud.h>
#include <Arduino_ConnectionHandler.h>

// Substitua com os dados gerados no seu painel do Arduino Cloud
const char DEVICE_LOGIN_NAME[]  = "12c779c5-5140-4166-af74-c1dc03cc8e59";
const char SSID[]               = "Galaxy fernando";
const char PASS[]               = "12345678";
const char DEVICE_KEY[]         = "cA4KeDVWMxJxEoX6PfuZsis#M";

// Variáveis sincronizadas com a Nuvem e com o Expo Go
float temperature;
bool vibration;
float temp_max;      
float temp_min;      
bool alarm_active;   

// Funções de callback para quando os limites mudarem na nuvem
void onTempMaxChange();
void onTempMinChange();

void initProperties(){
  ArduinoCloud.setBoardId(DEVICE_LOGIN_NAME);
  ArduinoCloud.setSecretDeviceKey(DEVICE_KEY);
  
  // Registrando as propriedades
  ArduinoCloud.addProperty(temperature, READ, ON_CHANGE, NULL);
  ArduinoCloud.addProperty(vibration, READ, ON_CHANGE, NULL);
  ArduinoCloud.addProperty(temp_max, READWRITE, ON_CHANGE, onTempMaxChange);
  ArduinoCloud.addProperty(temp_min, READWRITE, ON_CHANGE, onTempMinChange);
  ArduinoCloud.addProperty(alarm_active, READ, ON_CHANGE, NULL);
}

WiFiConnectionHandler ArduinoIoTPreferredConnection(SSID, PASS);
