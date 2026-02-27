**Projeto War em C — Evolução por Níveis**

Esse projeto foi desenvolvido em três níveis de dificuldade: Novato, Aventureiro e Mestre.
A ideia foi começar com algo simples e ir adicionando complexidade conforme os conceitos de C iam ficando mais claros.

O foco principal foi praticar:

- Structs

- Ponteiros

- Alocação dinâmica de memória

- Modularização

- Manipulação de strings

- Simulação com números aleatórios

Cada nível adiciona uma camada nova ao sistema.

**Nível Novato — Cadastro de Territórios**

No nível Novato eu implementei o básico: um sistema para cadastrar territórios.

O que ele faz:

- Cria uma struct Territorio

- Permite cadastrar 5 territórios

- **Armazena:** Nome, Cor do exército, Quantidade de tropas, Exibe todos os dados após o cadastro

**O que eu pratiquei aqui:**

- Criação e uso de struct

- Vetor de structs

- Laço for

- Uso de scanf

- Organização básica do código

Foi a base do projeto. Aqui eu entendi como agrupar dados relacionados usando estruturas.

**Nível Aventureiro — Sistema de Ataque**

Nesse nível o projeto começou a ficar mais interessante.
Eu implementei a mecânica de batalha entre territórios.

**O que foi adicionado:**

- Alocação dinâmica com malloc / calloc

- Uso real de ponteiros

- Função atacar() que simula rolagem de dados (1 a 6)

- Transferência de tropas ao vencer

- Mudança de cor do território conquistado

- Liberação de memória com free()

**Como funciona o ataque:**

- O jogador escolhe território atacante e defensor

- O sistema sorteia um dado para cada lado

- Quem tirar o maior número vence

**Se o atacante vencer:**

- Conquista o território

- Transfere metade das tropas

**Se perder:**

- Perde uma tropa

**O que eu pratiquei aqui:**

- Ponteiros para manipular structs

- Passagem por referência

- rand() e srand(time(NULL))

- Validação de entradas

- Organização modular do código

Esse nível já começa a parecer um mini jogo funcional.

**Nível Mestre — Missões Estratégicas**

Aqui eu deixei o sistema mais próximo da ideia original do War.
Cada jogador recebe uma missão secreta no início do jogo.

**O que foi implementado:**

- Vetor de missões estratégicas (strings)

- Sorteio automático de missão

- Armazenamento dinâmico da missão de cada jogador

- Verificação automática da condição de vitória

- Declaração de vencedor quando a missão é cumprida

**Exemplos de missões:**

- Conquistar 3 territórios

- Eliminar a cor Vermelha

- Acumular 20 tropas

**O que acontece durante o jogo:**

- A missão é exibida apenas uma vez no início

- Após cada ataque o sistema verifica silenciosamente se alguém venceu

- Se a condição for atingida, o jogo encerra

**O que eu pratiquei aqui:**

- Manipulação avançada de strings (strcpy, strstr, strcmp)

- Uso mais consciente de ponteiros

- Separação clara de responsabilidades entre funções

- Gerenciamento completo de memória

- Integração de várias regras dentro de um fluxo único

Esse foi o nível onde o projeto realmente virou um sistema estruturado.

- Conceitos Consolidados

**Durante os três níveis eu trabalhei com:**

- Structs

- Vetores

- Ponteiros

- Alocação dinâmica

- Modularização

- Funções com passagem por valor e referência

- Manipulação de memória

- Simulação de lógica de jogo

- Interface gráfica futuramente

Esse projeto foi construído de forma progressiva para fixar os principais fundamentos da linguagem C de maneira prática e aplicada a um jogo estratégico.
