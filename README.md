# scanner_ir

O projeto scanner_ir é uma ferramenta simples para identificar e mapear os códigos de um controle remoto infravermelho utilizando Arduino e a biblioteca IRremote. Ele foi criado como suporte para outros projetos que dependem de controle IR, como o Relogino IR, permitindo descobrir rapidamente o valor hexadecimal de cada botão de qualquer controle remoto universal ou específico.

## Funcionalidade

O programa escuta os sinais recebidos pelo módulo IR e exibe no Serial Monitor o código hexadecimal correspondente a cada botão pressionado. O primeiro botão pressionado é automaticamente definido como o “botão OK” e serve para encerrar o processo de mapeamento.

Enquanto o mapeamento está ativo, cada botão diferente pressionado tem seu código salvo e impresso no Serial Monitor. Ao pressionar novamente o botão inicial (botão OK), o programa encerra a captura e lista todos os códigos registrados na sessão.

## Hardware utilizado

Arduino Uno (ou compatível)

Módulo receptor IR (por exemplo, VS1838B)

Jumpers e protoboard

## Ligações principais

Componente	Pino no Arduino	Descrição
Receptor IR	A4	Pino de leitura dos sinais infravermelhos

O pino do receptor IR pode ser ajustado conforme a necessidade, bastando alterar a linha *define IR_RECEIVE_PIN A4* no início do código.

## Bibliotecas utilizadas

IRremote.hpp — Utilizada para decodificar os sinais recebidos pelo sensor infravermelho.

## Funcionamento geral

Ao iniciar o programa, o Serial Monitor exibe instruções para o usuário.

O primeiro botão pressionado no controle é registrado como o botão “OK”.

Em seguida, cada novo botão pressionado tem seu código hexadecimal lido e armazenado.

Quando o usuário pressiona novamente o botão “OK”, o mapeamento é encerrado e a lista completa de códigos é exibida.

O processo pode ser reiniciado simplesmente resetando o Arduino.

Durante a execução, o código ignora leituras inválidas (valor 0) após o primeiro botão definido, evitando falsos registros causados por ruído no sinal.

## Estrutura do código

O programa é organizado de forma simples:

setup() — Inicializa o receptor IR e a comunicação serial, exibindo instruções iniciais.

loop() — Monitora os sinais IR, armazena os códigos recebidos e encerra o mapeamento quando o botão OK é pressionado novamente.

## Saída esperada

A execução típica no Serial Monitor segue esta sequência:

Mapeamento de Controle IR
Aperte um botão de cada vez.
O PRIMEIRO botão pressionado será usado para encerrar o mapeamento.

Botão OK definido: 0xE31CFF00
Agora pressione os demais botões para mapear.

Código 1 armazenado: 0xBA45FF00
Código 2 armazenado: 0xB946FF00
Código 3 armazenado: 0xF708FF00

=== Mapeamento encerrado ===
Botão OK: 0xE31CFF00
Lista de códigos recebidos:
1: 0xBA45FF00
2: 0xB946FF00
3: 0xF708FF00

## Integração com outros projetos

Os códigos obtidos pelo scanner_ir podem ser utilizados diretamente em projetos que envolvem controle remoto, substituindo os valores dentro das instruções switch-case do código principal.
Um exemplo de aplicação direta é o projeto Relogino IR, que utiliza esses códigos para controlar funções como ajuste de horário e acionamento de relés via controle remoto.

## Observações

O scanner_ir foi desenvolvido para fins educativos e de prototipagem, permitindo o uso de qualquer controle remoto infravermelho disponível.
O limite de armazenamento (50 códigos) é apenas teórico e pode ser ajustado conforme a necessidade. O programa não depende de nenhum hardware adicional além do receptor IR, tornando-o leve e de rápida execução.