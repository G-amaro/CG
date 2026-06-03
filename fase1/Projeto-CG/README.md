# Projeto de Computação Gráfica - Fase 1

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
   ./generator cone 1 2 4 3 cone_1_2_4_3.3d
   ./generator sphere 1 10 10 sphere_1_10_10.3d
   ./generator box 2 3 box_2_3.3d
   ./generator plane 2 3 plane_2_3.3d
  ```
Certifica-te que os ficheiros .3d aprecem na pasta /models.

2. Executar o Motor

O motor recebe um ficheiro XML como argumento.Exemplo:
  ```bash
  ./engine "../test files/test_files_phase_1/test_1_5.xml"
  ```
