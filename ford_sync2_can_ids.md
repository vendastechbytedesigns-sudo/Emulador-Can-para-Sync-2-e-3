# Tabela de IDs CAN Utilizados (Ford SYNC 2 APIM + Focus ACM)

| CAN ID (Hex) | DLC | Intervalo / Disparo | Payload (Hex) | Módulo Simulado | Função e Utilização no Projeto |
| :--- | :---: | :---: | :--- | :--- | :--- |
| **`0x048`** | 8 | `100 ms` | `00 00 00 00 07 00 E0 00` | BCM / IPC | **Power Mode & Wake-up:** Acorda o APIM e mantém a tela e o sistema ligados na bancada. |
| **`0x213`** | 8 | `100 ms` | `FF FF 08 21 80 11 FF 41` | BCM / Ignição | **Status de Ignição (RUN):** Informa chave virada e motor/sistema ativo, evitando desligamento por economia de energia. |
| **`0x167`** | 8 | `100 ms` | `00 80 00 00 00 1A 39 00` | BCM / Energia | **Gerenciamento de Bateria:** Reporta tensão normal do sistema elétrico para o APIM e o ACM liberarem o áudio. |
| **`0x202`** | 8 | `100 ms` | `04 F3 48 00 60 00 00 00` | BCM / Chassis | **Status Geral do Veículo:** Mantém a sincronia básica de estado do veículo no barramento. |
| **`0x204`** | 8 | `100 ms` | `C0 00 7D 00 00 00 00 00` | BCM / Acessórios | **Estado de Acessórios:** Confirma linha de acessórios ativa para o subsistema de multimídia. |
| **`0x2A1`** | 8 | `200 ms` | `FF FF FF FF 00 00 00 00` | FCIM (Painel) | **FCIM Alive (Idle):** Simula a presença do painel frontal de botões em repouso, evitando o *timeout* de 7s do menu de entretenimento. |
| **`0x20A`** | 8 | `200 ms` | `00 80 00 00 00 00 07 D0` | Gateway / Rede | **Handshake APIM <-> ACM:** Mantém a comunicação e o vínculo lógico ativos entre o APIM (Fusion) e o ACM (Focus). |
| **`0x076`** | 8 | `200 ms` | `BE BE EF D3 FE 00 00 00` | BCM / NM | **Keep-Alive de Rede:** Quadro cíclico de presença da rede CAN do veículo. |
| **`0x077`** | 8 | `200 ms` | `F8 00 17 FF 00 01 C1 00` | BCM / NM | **Keep-Alive Complementar:** Segundo quadro cíclico de gerenciamento de rede para estabilidade do barramento. |
| **`0x415`** | 8 | `500 ms` | `0F FF 00 08 C8 FA 0F FF` | BCM / Iluminação | **Controle de Dimmer / Iluminação:** Define o brilho da tela e do painel (evita tela apagada ou em modo noturno travado). |
| **`0x109`** | 8 | `500 ms` | `00 03 01 00 00 00 00 28` | PCM / ABS | **Velocidade do Veículo (0 km/h):** Informa carro parado para liberar menus bloqueados em movimento (ex.: pareamento Bluetooth e configurações). |
| **`0x2A4`** | 8 | Único (`25x` após 4s) | `20 8C 36 23 04 21 0F 04` | FCIM / Volante | **Ajuste de Volume (100%):** Enviado em rajada de 25 frames (a cada `40 ms`) após o boot para subir o volume master do ACM sem painel físico. |

---

## Notas Técnicas

* **Arquitetura (APIM & ACM):**
  * **APIM (*Accessory Protocol Interface Module*):** Processa a interface do sistema SYNC 2 (tela sensível ao toque, Bluetooth, USB, comandos de voz e navegação) e envia comandos de áudio pela rede CAN.
  * **ACM (*Audio Control Module*):** Responsável pela sintonização AM/FM, leitura de mídia, recepção do áudio do APIM e amplificação para os alto-falantes.
* **Velocidade e Hardware:** Barramento configurado a **500 kbps** (HS-CAN) utilizando **ESP32 + MCP2515** (cristal de **8 MHz**) com resistor de terminação de **120 Ω** na bancada.
* **Controle de Buffer TX:** Como o controlador MCP2515 possui apenas **3 buffers de hardware (`TXB0`–`TXB2`)**, a rotina de envio aguarda a liberação de slot (`ERROR_ALLTXBUSY`) antes de despachar novos quadros, garantindo que nenhuma mensagem periódica seja descartada.
* **Isolamento de Colisões:** IDs nativos do próprio ACM (como `0x42F` e `0x3CA`) não são transmitidos pelo emulador para evitar conflito de arbitragem no barramento.
