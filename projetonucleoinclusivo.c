#include <stdio.h>

//Objeto aluno

typedef struct {
  int mat;

  char nome[20];

  float med;

}
TAluno;

FILE * paluno; //Ponteiro - Cursor

TAluno aluno_aux, aluno_nulo; // Variaveis aluno para servir de auxiliar

void linha() { //Fazer uma linha assim "____________________________________"

  int i;

  for (i = 1; i <= 40; i++)

    printf("_");

}

void cabec() { //Escrever no arquivo "Faculdade Senac"

  linha();

  printf(" FACULDADE SENAC ");

  linha();

}

void abre_arquivo() { // Só abre ou cria o arquivo

  paluno = fopen("aluno.txt", "r+b"); //Abre o arquivo se existir

  if (paluno == NULL) //Se o arquivo não existir

    paluno = fopen("aluno.txt", "w+b"); //Cria novo arquivo

}

void inserir() { //Inserir novo registro

  int resp;

  do {

    cabec();

    printf("\n\nCadastrar novo aluno\n\n");

    printf("\nMatricula: ");

    scanf("%d", & aluno_aux.mat); //Lê matricula do aluno

    printf("\nNome.....: ");

    scanf("%s", & aluno_aux.nome); //Lê nome do aluno

    printf("\nMedia....: ");

    scanf("%f", & aluno_aux.med); //Lê media do aluno

    fseek(paluno, 0, SEEK_END); //Move o cursor para o final do arquivo

    fwrite( & aluno_aux, sizeof(TAluno), 1, paluno); // Ele armazena a variavel aluno-auxiliar que obteve as informações da leitura acima, no arquivo texto.

    printf("\n\nAluno cadastrado com sucesso!\n\n");

    printf("\nDeseja cadastrar outro: (1-sim/0-nao)? ");

    scanf("%d", & resp); //Se le digitar 1 ele volta para o do por causa do while.

  } while (resp == 1);

}

int procura(int matp) //Esse metodo recebe um int como parametro

{
  int p; // Ponteiro inicia em 0 

  p = 0;

  rewind(paluno); //Move o cursor para o inicio

  fread( & aluno_aux, sizeof(TAluno), 1, paluno); // Lê o primeiro aluno da lista.

  while (feof(paluno) == 0) // Enquanto o cursor não tiver no final do arquivo.

  {
    if (aluno_aux.mat == matp) // Se a matricula do aluno lido for igual a matricula informada no parametro do metodo...

      return p; // Retorna a posicao do aluno.

    else // Senão

    {
      fread( & aluno_aux, sizeof(TAluno), 1, paluno); // Lê o aluno a partir de onte o ponteiro parou.

      p++; // Aumenta o valor da posicao

    }

  }

  return -1; // Caso ele não ache nada, ele retorna -1 pois a matricula do aluno procurado 

}

void mostre(int pos) //Ele recebe a posicao do aluno como parametro

{
  fseek(paluno, pos * sizeof(TAluno), SEEK_SET); // Move o cursor para a posicao informada no parametro do metodo

  fread( & aluno_aux, sizeof(TAluno), 1, paluno); // Lê o aluno que está posicionado no ponteiro.

  printf("\n\n");

  linha();

  printf("\nMatricula    Nome    Media\n"); // Cabeçalho

  linha();

  printf("\n%5d %-15s %3.1f\n", aluno_aux.mat, aluno_aux.nome, aluno_aux.med); // Exibe dados do aluno

  linha();

}

void consultar() { // Não recebe parametro e não retorna nada.

  int resp, matcon, posicao; // Resposta, matricula que será consultada, posicao.

  do {
    cabec();

    printf("\n\nConsultar Aluno\n\n\n");

    printf("Matricula do aluno: ");

    scanf("%d", & matcon); // Lê matricula do aluno que deseja consultar

    posicao = procura(matcon); // variavel posicao vai receber o valor que vai vir do metodo procura, o mesmo recebe como parametro a matricula que deseja ser consultada

    if (posicao == -1) // Se a posicao do aluno no arquivo for -1

      printf("\n\nMatricula nao encontrada!\n\n");

    else // Senão

      mostre(posicao); // Chama o metodo mosrar e paça como parametro a posicao do aluno; Se é o primeiro do arquivo, segundo... etc

    printf("\n\nDeseja consultar outro (1-sim/0-nao)? ");

    scanf("%d", & resp); //Se le digitar 1 ele volta para o do por causa do while.

  } while (resp == 1);

}

void remover() { //Metodo para remover não recebe parametro e não retorna nada.

  int matrem, conf, resp, posicao; // Matricula, Confirmação, Resposta, Posicao.

  aluno_nulo.mat = 0; // Matricula do aluno nulo é 0

  aluno_nulo.med = 0; // Media do aluno nulo é 0

  do {
    cabec();

    printf("\n\nRemover aluno\n\n\n");

    printf("Matricula: ");

    scanf("%d", & matrem);

    posicao = procura(matrem); // variavel posicao vai receber o valor que vai vir do metodo procura, o mesmo recebe como parametro a matricula que deseja ser consultada

    if (posicao == -1) // Se a posicao do aluno no arquivo for -1

      printf("\nAluno nao encontrado!!");

    else {
      mostre(posicao); // Chama o metodo mosrar e paça como parametro a posicao do aluno; Se é o primeiro do arquivo, segundo... etc

      printf("\n\nDeseja remover o aluno(1-sim/0-nao)? ");

      scanf("%d", & conf);

      if (conf == 1) { // Se a reposta do usuario for 1 

        fseek(paluno, posicao * sizeof(TAluno), SEEK_SET); // Move o cursor para a posicao informada no parametro do metodo

        fwrite( & aluno_nulo, sizeof(TAluno), 1, paluno); // Insere dados do aluno nulo vazios no local do aluno a ser deletado

        printf("\n\nAluno removido com sucesso!");

      } else

        printf("\nRemocao cancelada!");

    }

    printf("\n\n\nDeseja remover outro(1-sim/0-nao)? ");

    scanf("%d", & resp);

  } while (resp == 1);

}

void alterar()

{
  int matalt, conf, resp, posicao;

  do {
    cabec();

    printf("\n\nAlterar media do aluno\n\n\n");

    printf("Matricula que deseja alterar a media: ");

    scanf("%d", & matalt);

    posicao = procura(matalt);

    if (posicao == -1)

      printf("\nAluno,nao encontrado!!");

    else

    {
      mostre(posicao);

      printf("\n\nAlterar a media do aluno(1-sim/0-nao)? ");

      scanf("%d", & conf);

      if (conf == 1)

      {
        printf("\nNova media: ");

        scanf("%f", & aluno_aux.med);

        printf("\nMedia alterada com sucesso! \n\n");

        fseek(paluno, posicao * sizeof(TAluno), SEEK_SET);

        fwrite( & aluno_aux, sizeof(TAluno), 1, paluno);

        mostre(posicao);

      } else

        printf("\n\nAlteracao cancelada!\n\n");

    }

    printf("\n\nDeseja alterar outro (1-sim/0-nao)? ");

    scanf("%d", & resp);

  } while (resp == 1);

}

void listagem() {

  cabec();

  printf("\n\nListagem Geral\n\n\n");

  linha();

  printf("\nMatricula    Nome     Media\n");

  linha();

  rewind(paluno);

  fread( & aluno_aux, sizeof(TAluno), 1, paluno);

  while (feof(paluno) == 0) {

    if (aluno_aux.mat != 0)

      printf("\n%5d %-15s %3.1f\n", aluno_aux.mat, aluno_aux.nome, aluno_aux.med);

    fread( & aluno_aux, sizeof(TAluno), 1, paluno);

  }

  linha();

  printf("\ntecle enter para voltar ao menu...");

}

int main() {

  int op;

  abre_arquivo();

  do {

    cabec();

    printf("\n\nOpcoes: \n\n\n");

    printf(" 1- Cadastrar novo aluno\n\n");

    printf(" 2- Remover aluno\n\n");

    printf(" 3- Consultar aluno por matricula\n\n");

    printf(" 4- Alterar media do aluno\n\n");

    printf(" 5- Listagem geral\n\n");

    printf(" 0- Sair\n\n");

    linha();

    printf("\nInforme a opcao desejada: ");

    scanf("%d", & op);

    switch (op) {

    case 1:
      inserir();
      break;

    case 2:
      remover();
      break;

    case 3:
      consultar();
      break;

    case 4:
      alterar();
      break;

    case 5:
      listagem();
      break;

    case 0:
      fclose(paluno);
      break;

    default:
      printf("\n\n\aOpcao invalida!");

      break;

    }

  } while (op != 0);

  return 0;
}