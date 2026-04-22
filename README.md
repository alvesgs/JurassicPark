# Projeto Dino Runner

## Descrição

Este projeto é uma implementação do famoso jogo "Dino Runner" (inspirado no jogo offline do navegador Chrome) para Arduino. O jogo é exibido em um display LCD I2C e controlado por um controle remoto infravermelho (IR). O jogador controla um dinossauro que deve pular ou abaixar para evitar obstáculos como cactos e pterodáctilos.

## Funcionalidades

- **Controle do Dinossauro**: Pular e abaixar para evitar obstáculos.
- **Obstáculos Aleatórios**: Cactos (que aparecem no chão) e pterodáctilos (que voam).
- **Pontuação**: Aumenta a cada obstáculo evitado.
- **Dificuldade Progressiva**: A velocidade aumenta a cada 5 pontos.
- **Game Over e Reinício**: O jogo para quando há colisão e reinicia automaticamente após 3 segundos.

## Requisitos de Hardware

- Placa Arduino (qualquer modelo compatível, como Uno, Mega, etc.)
- Display LCD I2C (16x2 caracteres, endereço padrão 0x27 ou 0x39)
- Receptor IR (conectado ao pino 11)
- Controle remoto IR (compatível com o receptor usado)
- Cabos de conexão

## Requisitos de Software

- Arduino IDE (versão 1.8 ou superior)
- Bibliotecas Arduino:
  - `LiquidCrystal_I2C` (para controle do display LCD)
  - `IRremote` (para controle remoto IR)

### Instalação das Bibliotecas

1. Abra o Arduino IDE.
2. Vá em **Sketch > Incluir Biblioteca > Gerenciar Bibliotecas**.
3. Procure e instale as bibliotecas:
   - `LiquidCrystal I2C` (por Frank de Brabander)
   - `IRremote` (por shirriff)

## Como Instalar e Executar

1. **Clone ou baixe o repositório**: Copie o arquivo `DINO.INO` para uma pasta com o mesmo nome.
2. **Abra no Arduino IDE**: Abra o arquivo `DINO.INO`.
3. **Configure o Hardware**:
   - Conecte o display LCD I2C aos pinos SDA e SCL do Arduino (geralmente A4 e A5 no Uno).
   - Conecte o receptor IR ao pino 11.
4. **Verifique e Faça Upload**: Clique em **Verificar** e depois **Upload** para carregar o código no Arduino.
5. **Execute**: O jogo iniciará automaticamente após o upload.

## Controles

- **Botão 1 (código IR 0x0C)**: Fazer o dinossauro pular.
- **Botão 0 (código IR 0x16)**: Fazer o dinossauro abaixar (apenas quando no chão).

Certifique-se de que seu controle remoto IR envie os códigos corretos. Você pode ajustar os códigos no código-fonte se necessário.

## Estrutura do Código

- **Setup**: Inicializa o LCD, receptor IR e cria caracteres customizados.
- **Loop Principal**: Verifica entrada, atualiza posição do dinossauro, desenha elementos na tela, verifica colisões e aumenta dificuldade.
- **Funções Auxiliares**:
  - `checkInput()`: Processa comandos do controle remoto.
  - `gameOver()`: Exibe tela de game over e reinicia o jogo.

## Personagens Customizados

O jogo usa caracteres customizados criados com pixels:

- Dino normal
- Dino abaixado
- Cacto
- Pterodáctilo

## Solução de Problemas

- **Display não funciona**: Verifique o endereço I2C do LCD (pode ser 0x27 ou 0x39). Ajuste no código se necessário.
- **Controle remoto não responde**: Teste os códigos IR. Você pode adicionar `Serial.println(comando);` em `checkInput()` para depurar.
- **Jogo muito rápido/lento**: Ajuste a variável `velocidade` no código.
- **Colisões incorretas**: Verifique a lógica de colisão no loop principal.

## Licença

Este projeto é de código aberto. Sinta-se à vontade para modificar e distribuir.

## Contribuições

Contribuições são bem-vindas! Abra issues ou pull requests no repositório.