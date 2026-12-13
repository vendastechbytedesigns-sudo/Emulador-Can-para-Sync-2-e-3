# Emulador-Can-para-Sync-2-e-3
Emulador CAN para Ford Sync 2 e 3, destinado ao uso contínuo ou temporário (para atualizações) fora do carro

Vamos lá, primeiramente vamos explicar o que atualmente está funcionando e o que não está funcionando:

Funcionando:
- Menu multimédia
- Menu telefone e pareamento de dispositivos Bluetooth
- Reprodução e controle de musicas via Bluetooth
- Sintonização de rádios FM

Não funcionando (e porque):
- Menu Navegação (falta de integração com HUB USB)
- USB e A/V (falta de integração com HUB USB)
- Menu Climatização (Falta do módulo de climatização)

Como Utilizar o Projeto:

Primeiramente, o projeto necessita de um ESP32 e um módulo MCP2515 de 8mHz, este projeto foi baseado na biblioteca AutoWP MCP2515, portanto, baixe ela das fontes oficiais de download

Agora, vamos para a pinagem, recomendo se você tem a possibilidade de comprar o chicote, seja só os conectores, ou o chicote completo de um carro doador, que compre, mas se não tem disponibilidade, o modo pino a pino será descomplicado neste guia, vá até o arquivo PINOUT e prepare muita paciência e muitos fios jumper femea-femea

Após resolver o ESP e a pinagem, simplesmente carregue o programa no seu ESP, (IMPORTANTE) Ligue o 12V antes de ligar o ESP, ligue o ESP, e utilize conforme o seu desejo
