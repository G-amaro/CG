# Projeto de Computação Gráfica - Fase 2

Este projeto consiste num gerador de primitivas gráficas e num motor de visualização 3D.

## Pré-requisitos
* **CMake** (versão 3.10 ou superior)
* **OpenGL** e **GLUT** (No macOS, já vêm com o sistema)

## Como Compilar
1. Entra na pasta do projeto.
2. Cria e entra na pasta de build:
   ```bash
   mkdir build && cd build
   ```
3. Confiração e compilação:
   ```bash
   cmake ..
   make
   ```
## Como Usar
1. Gerar Modelos

Dentro da pasta build, usa o generator para gerar os .3d pedidos nos xml d aapsta test files. Comandos:
  ```bash
   # Esfera unitária (Sol, Planetas e Luas)
   ./generator sphere 1 30 30 sphere_unit.3d

   # Torus fino (Órbitas - Opcional)
   ./generator torus 1 0.01 60 60 torus_unit.3d

   # Torus espesso (Anéis de Saturno)
   ./generator torus 1 0.1 40 40 torus_ring_unit.3d
  ```
Outras prmitivas suportadas:
  ```bash
 ./generator cone 1 2 4 3 cone_1_2_4_3.3d
 ./generator sphere 1 10 10 sphere_1_10_10.3d
 ./generator box 2 3 box_2_3.3d
 ./generator plane 2 3 plane_2_3.3d
  ```

Certifica-te que os ficheiros .3d aprecem na pasta /models.

2. Executar o Motor

O motor recebe um ficheiro XML como argumento. O parser agora suporta grupos hierárquicos (\<group>) e transformações (\<translate>, \<rotate>, \<scale>).

Exemplo para correr o Sistema Solar:
  ```bash
   ./engine "../scenes/solar_system_V1.xml"
  ```
3. Controlos e Navegação (Extras da Fase 2)

O motor inclui uma Câmara Interativa Orbital e atalhos de visualização para inspecionar a cena:

| Categoria | Teclas e Ações |
| :--- | :--- |
| **Navegação Orbital** | `Setas ← / →` (Rodar horizontalmente), `Setas ↑ / ↓` (Rodar verticalmente) |
| **Zoom da Câmara** | `W` (Aproximar / Zoom In), `S` (Afastar / Zoom Out) |
| **Modos de Visualização** | `1` (Pontos), `2` (Arame/Wireframe - Default), `3` (Sólido/Fill) |
| **Ferramentas / Debug** | `P` (Ligar / Desligar Eixos X, Y, Z) |
