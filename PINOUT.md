Seja se você escolheu o lado dificil da ligação pino a pino, ou se você comprou somente os conectores e tem que fazer o resto do chicote, aqui estou descomplicando o pinout dos dois módulos que utilizei nesse projeto

Antes de falar sobre pinagem, vamos definir cada conector, primeiramente este é o conector da APIM (Accessory Protocol Interface Module/Tela do sync):
<img width="1280" height="960" alt="WhatsApp Image 2026-12-13 at 20 22 46" src="https://github.com/user-attachments/assets/61a0811b-6a92-44bd-8af0-40794159fba1" />

Este conector possui 54 pinos, iremos utilizar alguns, outros não consegui identificar a função e/ou não foi relevante para o uso fora do carro

Já estes são os conectores da ACM (Audio Control Module), sendo sincero, muitas IAs falaram que a pinagem é diferente entre os modelos de ACM, mas em meus testes completamente arriscaodos, não muda muita coisa não, muda mais o chicote do carro do que a ACM em si. Fato ironico: usei neste projeto uma ACM de focus com tela de 4" não touch e uma tela de Fusion 8" Sync 2 (MyFord Touch), também testei com uma APIM de sync 3, tudo com um pouco de programação funciona de forma perfeita. Voltando ao foco:
<img width="1280" height="960" alt="WhatsApp Image 2026-12-13 at 20 22 46 (1)" src="https://github.com/user-attachments/assets/e9080e95-f3c0-40ed-a6d5-67a36de3d575" />

Temos então o Conector A, onde varias coisas importantes como o barramento 12V+ e GND, e o barramento CAN está situado, e também temos o Conector B, que comunica diretamente com a APIM e recebe o audio do bluetooth, USB e A/V do hub usb (provavelmente), além do som de tela e alertas do sync

Definido os conectores, vamos as pinagens:

- *APIM - 54 Pinos*
  
1 - 12V Always On - Fonte recomendada para ligação conjunta de APIM, ACM e FCIM: 12v 30A real

3 - Pino 7 Conector B ACM

4 - Pino 21 Conector B ACM

10 e 11 - Hub USB*

16 e 17 - MS-CAN H e L (respectivamente) (não utilizado no meu projeto, mas caso for utilizar a FCIM (Front Control Interface Module/Frente do radio), a MS CAN é diretamente conectada com a FCIM

19 e 20 - HS-CAN H e L (respectivamente) - Ligar no CAN H e L do MCP2515 e fechar o jumper que completa a terminação 120k ohm da rede can, sem juntar até funciona mas pode causar falhas no barramento, caso for utilizar com o módulo gateway para diagnóstico, não faça o jumper

23 - Pino 11 Conector B ACM

24 - Pino 25 Conector B ACM

25 - Pino 12 Conector B ACM

26 - Pino 26 Conector B ACM

28 e 29 - Hub USB*

51 - Pino 6 Conector B ACM

52 - Pino 19 Conector B ACM



- *ACM - Conector A*

1 - 12v Always On

3 - 12V ACC (Ligar no 12v da fonte)

9, 10, 11, 12 - Speaker +

13 - GND

14 e 15 - HS-CAN H e L (mesma coisa da APIM)

18, 19, 20, 21 - Speaker -


*: Não coloquei a pinagem do Hub USB pois a pinagem que utilizei não conseguiu faze-lo funcionar, ainda estou confirmando e nas próximas atualizações já haverá a pinagem dele, mas de fato, ele vai ligado diretamente na APIM
