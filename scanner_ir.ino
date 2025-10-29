#include <IRremote.hpp>
#define IR_RECEIVE_PIN A4  // ajuste conforme seu pino do receptor IR

#define MAX_CODIGOS 50  // tamanho máximo da lista (só limite teórico)

unsigned long codigos[MAX_CODIGOS];
int indice = 0;
bool mapeando = true;
bool primeira_vez = true;
unsigned long botao_ok = 0;  // será definido pelo primeiro botão pressionado

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(IR_RECEIVE_PIN);

  Serial.println("Mapeamento de Controle IR");
  Serial.println("Aperte um botão de cada vez.");
  Serial.println("O PRIMEIRO botão pressionado será usado para encerrar o mapeamento.\n");
}

void loop() {
  if (IrReceiver.decode()) {
    unsigned long code = IrReceiver.decodedIRData.decodedRawData;

    // Ignora código 0, mas apenas depois de definido o botão OK
    if (!primeira_vez && code == 0) {
      IrReceiver.resume();
      return;
    }

    if (mapeando) {
      // Define o primeiro botão como "botão OK"
      if (primeira_vez) {
        botao_ok = code;
        primeira_vez = false;
        Serial.print("Botão OK definido: 0x");
        Serial.println(botao_ok, HEX);
        Serial.println("Agora pressione os demais botões para mapear.\n");
      }

      // Se for o botão OK, encerra o mapeamento e lista tudo
      else if (code == botao_ok) {
        Serial.println("\n=== Mapeamento encerrado ===");
        Serial.print("\Botão OK: ");
        Serial.print(": 0x");
        Serial.println(botao_ok, HEX);
        Serial.println("Lista de códigos recebidos:");
        for (int i = 0; i < indice; i++) {
          Serial.print(i + 1);
          Serial.print(": 0x");
          Serial.println(codigos[i], HEX);
        }
        mapeando = false;
      }

      // Caso contrário, armazena o código
      else {
        codigos[indice] = code;
        indice++;
        Serial.print("Código ");
        Serial.print(indice);
        Serial.print(" armazenado: 0x");
        Serial.println(code, HEX);
      }
    }

    IrReceiver.resume();  // pronto para o próximo sinal
  }
}
