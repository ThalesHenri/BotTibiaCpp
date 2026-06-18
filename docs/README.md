# Tibia CV Bot 🤖🎮

Um bot automatizado para Tibia desenvolvido em **C++**, utilizando **Visão Computacional (OpenCV)** para leitura de interface (GUI) e **Raylib** para renderização de uma interface gráfica/overlay de gerenciamento de forma leve e otimizada.

O foco central deste projeto é a **segurança e não-intrusividade**, eliminando a necessidade de ler ou injetar códigos diretamente na memória RAM (evitando detecções tradicionais de injeção de DLL), tratando o jogo puramente através de análise de imagem e simulação de hardware periférico.

---

## 📌 Abordagem do Projeto

O bot simula as ações de um jogador real interpretando diretamente a GUI do jogo através de processamento de imagens em tempo real.

* **Leitura de Tela:** Feita via OpenCV (Fácil implementação, independente de atualizações de ponteiros de memória).
* **Renderização da Interface:** Desenvolvido com Raylib utilizando uma janela sobreposta (*Overlay*) transparente e otimizada.
* **Simulação de Comandos:** Interações com o jogo via API nativa do Windows (`SendInput`).

---

## 🏗️ Arquitetura do Sistema e Threads

O software opera de forma assíncrona dividida em três Threads principais concorrentes que se comunicam através de um estado global protegido (*Thread-Safe* via Mutex):

+-------------------------------------------------------------------------+
|                        MIND / ESTADO GLOBAL                             |
|  Guarda: hp_atual, mana_atual, target_detectado, x_pos, y_pos, status   |
+-------------------------------------------------------------------------+
^                           ^                           |
| (Atualiza)                | (Atualiza)                | (Lê Estado)
+--------------+            +--------------+            +--------------+
|   THREAD 1   |            |   THREAD 2   |            |   THREAD 3   |
|   (CAP&CV)   |            |   (BRAIN)    |            |   (RAYLIB)   |
|              |            |              |            |              |
| 1. WinAPI    |            | 1. Avalia HP |            | 1. Renderiza |
|    Capture   |            |    e Mana    |            |    Janela    |
| 2. OpenCV    |----------> | 2. Decide    |            |    Transpar. |
|    Process   | (Sinais)   |    Ação      |            | 2. Desenha   |
| 3. Atualiza  |            | 3. Dispara   |            |    Status e  |
|    Estado    |            |    SendInput |            |    Overlays  |
+--------------+            +--------------+            +--------------+


---

## 📂 Estrutura de Pastas

```text
├── src/
│   ├── main.cpp                  # Inicialização, Loop Principal (Raylib) e Threads
│   ├── core/
│   │   ├── State.hpp             # Estruturas de dados globais (Thread-safe via Mutex)
│   │   └── Config.hpp            # Configurações globais (Hotkeys, limites de HP)
│   ├── modules/
│   │   ├── Capture.hpp/.cpp      # Captura de tela rápida via WinAPI (BitBlt/PrintWindow)
│   │   ├── Vision.hpp/.cpp       # Processamento OpenCV (Filtragem de cor, Template Matching)
│   │   ├── Input.hpp/.cpp        # Simulação de Teclado/Mouse (WinAPI SendInput)
│   │   └── Brain.hpp/.cpp        # Máquina de Estados (Lógica: Farm, Healer, Target)
│   └── ui/
│       └── Overlay.hpp/.cpp      # Renderização da GUI e desenhos na tela (Raylib)
├── assets/
│   ├── templates/                # Imagens recortadas dos monstros (Battle List / Tela)
│   └── config.ini                # Arquivo de configuração persistente
└── CMakeLists.txt                # Configuração de build (Vcpkg / OpenCV + Raylib)

🛠️ Detalhamento dos Componentes
1. Core (Mente do Bot)

    State.hpp: Centraliza os dados compartilhados do jogo de forma segura usando exclusão mútua (std::mutex), impedindo que a escrita do OpenCV interfira na leitura simultânea feita pela interface gráfica da Raylib.

    Config.hpp: Centraliza o mapeamento dinâmico de comandos do usuário (Ex: Tecla F1 para feitiços de cura como Exura, ou F2 para uso de poções de mana).

2. Modules (Músculos e Olhos)

    Capture: Tira capturas de tela (frames) de alta performance focando apenas na região do cliente ativo do Tibia.

    Vision: Transforma os frames em matrizes manipuláveis (cv::Mat). É responsável por:

        Analisar o nível das barras de vida e mana usando filtragem baseada em espaço de cores de pixels.

        Identificar e estruturar os monstros presentes através do algoritmo cv::matchTemplate comparando com a lista de alvos da Battle List.

    Brain: Implementa uma Máquina de Estados Finita (FSM) que avalia as condições atuais de jogo e decide o próximo passo:

        Se Estado == IDLE: Inicia busca ativa por monstros na tela.

        Se Estado == COMBAT: Ataca o alvo e gerencia o tempo de recarga de feitiços (cooldowns).

        Interrupção Crítica: Se HP < Limite Seguro, interrompe qualquer ação secundária e executa a rotina de cura com prioridade máxima.

    Input: Envia os comandos de volta para o sistema operacional simulando interações humanas usando delays pseudo-aleatórios e coordenadas dinâmicas para mitigar assinaturas comportamentais robóticas.

3. UI / Overlay (Interface Visual)

    Overlay: Inicializa o motor gráfico Raylib com flags de janela especializada de sistema (FLAG_WINDOW_TRANSPARENT, FLAG_WINDOW_TOPMOST e FLAG_WINDOW_UNFOCUSED).

    Providencia caixas de colisão visuais reais (bounding boxes) desenhadas por cima do próprio jogo para diagnosticar exatamente o que o algoritmo OpenCV está reconhecendo.

🚀 Funcionalidades Planejadas / Implementadas
Módulo	Funcionalidade	Status
Leitura	Captura de Tela WinAPI	⏳ Planejado
Leitura	Leitura de HP/Mana por Cor	⏳ Planejado
Leitura	Reconhecimento de Monstros/Loot Structs	⏳ Planejado
Locomoção	Leitura de Minimapa e Pathfinding X,Y	⏳ Planejado
Rotinas	Loop de Farm, Auto-loot e Alvos	⏳ Planejado
Rotinas	Combate Seguro & Matar Bosses	⏳ Planejado
Interface	Painel de Controle Raylib Overlay	⏳ Planejado
Interface	Logs de Atividade (XP/h, Status)	⏳ Planejado
💻 Pré-requisitos para Desenvolvimento

Para compilar e rodar este projeto localmente, seu ambiente precisará de:

    Compilador C++ compatível com C++17 ou superior (Visual Studio 2022 recomendado).

    CMake (v3.20+).

    Gerenciador de Pacotes Vcpkg (Para fácil resolução de dependências).

Instalação das Dependências via Vcpkg:
Bash

vcpkg install opencv4:x64-windows
vcpkg install raylib:x64-windows

⚖️ Isenção de Responsabilidade (Disclaimer)

Este projeto foi desenvolvido estritamente para fins educacionais e de pesquisa em automação, visão computacional e arquitetura de sistemas multithread em C++. O uso de ferramentas de automação pode violar os Termos de Serviço do jogo alvo, podendo resultar em punições ou banimento permanente de contas. Os desenvolvedores não se responsabilizam pelo uso indevido deste software, use-o por sua conta e risco.

Desnvolvido por:
    #1- TH.
    #2- XL.
