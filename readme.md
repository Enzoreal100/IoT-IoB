Aqui está uma proposta completa e estruturada de `README.md` que você pode adicionar ao seu repositório. Ele resume exatamente o que foi abordado na sua aula, explicando a integração entre a visão computacional e o hardware.

---

# Controle de LED via Visão Computacional (MediaPipe + Arduino)

Este projeto integra Visão Computacional e Eletrônica básica. Utilizando uma webcam, o sistema rastreia os movimentos da mão e envia comandos via porta serial para um Arduino, que liga ou desliga um LED dependendo da posição do seu dedo indicador na tela.

## 🛠️ Tecnologias Utilizadas

* **Python 3**
* **OpenCV (`cv2`)**: Para captura, manipulação e exibição do vídeo da webcam.
* **MediaPipe**: Para detecção e mapeamento em tempo real dos pontos de referência (landmarks) da mão. * **PySerial (`serial`)**: Para estabelecer a comunicação serial entre o script Python e a placa Arduino.
* **C++ (Arduino IDE)**: Para receber os comandos e acionar o hardware.

## ⚙️ Como Funciona (Resumo do Projeto)

O projeto é dividido em duas frentes que se comunicam de forma contínua: o cérebro da operação (Python) e o atuador (Arduino).

### 1. O Código do Arduino (`send_to_ardu.ino`)

O Arduino atua como um receptor passivo, esperando instruções chegarem pela porta serial.

* 
**Configuração Inicial**: O código define o pino 8 como a saída digital para o LED e inicia a comunicação serial a uma taxa de 9600 baud.


* **Lógica de Acionamento**: O loop principal verifica constantemente se há dados chegando na porta serial.
* Se receber o caractere `'1'`, ele ativa (HIGH) o pino do LED, acendendo-o.


* Se receber o caractere `'2'`, ele desativa (LOW) o pino do LED, apagando-o.





### 2. O Script Python (`get_cv_point.py`)

Este script captura a imagem da câmera, processa a posição da mão usando inteligência artificial e toma a decisão de qual comando enviar.

* **Inicialização da Serial**: Abre a conexão serial na porta `COM5` a 9600 baud para conversar diretamente com o Arduino.
* **Configuração do MediaPipe**: Carrega o modelo de IA base (`hand_landmarker.task`) configurado para o modo de vídeo (leitura contínua), focando em detectar até 1 mão na tela.
* **Processamento de Imagem**: O frame capturado pela webcam é redimensionado para 500x500 pixels e convertido de BGR (padrão de cores do OpenCV) para RGB (padrão exigido pelo MediaPipe).
* **Mapeamento e Lógica**:
* O modelo rastreia a mão detectada e extrai as coordenadas. O foco deste código está na **ponta do dedo indicador** (que corresponde ao índice `8` no mapeamento do MediaPipe).
* O script avalia a posição no eixo Y (vertical) da ponta do indicador (`index_finger_y`).
* **Se a posição Y for menor que 0.5** (indicando que o dedo está na metade superior da tela), o Python escreve o byte `b'1'` na porta serial para acender o LED.
* **Caso contrário** (o dedo desceu para a metade inferior da tela), escreve `b'2'` para apagar o LED.


* **Feedback Visual**: Para facilitar a visualização do rastreamento, o código desenha pequenos pontos verdes sobre todas as juntas da mão detectadas na janela de vídeo.

## 🚀 Passo a Passo para Executar

### Pré-requisitos de Hardware:

1. Placa Arduino conectada ao PC via USB. *(Nota: Verifique na sua IDE se a placa assumiu a porta `COM5`. Caso seja outra porta, atualize a linha `serial.Serial('COM5', ...)` no script Python).*
2. Um LED conectado ao pino digital 8 do Arduino (lembre-se de usar um resistor em série e ligar a perna menor ao GND).

### Pré-requisitos de Software:

1. Instale as bibliotecas Python necessárias via terminal:
```bash
pip install opencv-python mediapipe pyserial

```


2. Baixe o arquivo de modelo do MediaPipe chamado `hand_landmarker.task` (disponível na documentação oficial do Google for Developers) e coloque-o na mesma pasta do seu script `get_cv_point.py`.

### Execução:

1. Faça o upload do código `send_to_ardu.ino` para a sua placa Arduino usando a Arduino IDE.
2. **Feche o Monitor Serial** da Arduino IDE. (Se ele ficar aberto, a porta `COM5` ficará bloqueada e o Python dará erro de permissão).
3. Execute o script Python:
```bash
python get_cv_point.py

```


4. Uma janela de vídeo se abrirá. Levante a mão em frente à câmera: ao mover o dedo indicador para a parte superior da tela, o LED físico vai acender. Ao baixar o dedo, ele vai apagar.
5. Para encerrar o programa com segurança, aperte a tecla `q` com a janela de vídeo selecionada.

---

Gostaria que eu gerasse comentários explicativos dentro do próprio código Python para você deixar salvo como material de estudo também?