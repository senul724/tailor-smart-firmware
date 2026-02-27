#define CLK_PIN 25 
#define DT_PIN  26 

int counter = 0;
int clk_prev;

void setup() {
  Serial.begin(115200);

  pinMode(CLK_PIN, INPUT);
  pinMode(DT_PIN, INPUT);

  clk_prev = digitalRead(CLK_PIN);
  int dt_prev = digitalRead(DT_PIN);

  Serial.print(" start clk: ");
  Serial.print(clk_prev);
  Serial.print(" - dt: ");
  Serial.println(dt_prev);
}


void loop() {
  int clk = digitalRead(CLK_PIN);
  int dt = digitalRead(DT_PIN);

  if(clk != clk_prev){
    clk_prev = clk;
    if(clk == dt){
        counter --;
      } else{
        counter ++;
    }

    Serial.print("measurement: ");
    Serial.print(counter * 0.125);
    Serial.println(" inches");
  }
}
