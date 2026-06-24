#include <stdio.h>
#include <locale.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#define MAX_CADASTRO 100

typedef struct {
	int id;
	char nome [128];
	char telefone [16];
	char endereco [255];
}Cadastro;

void cadastrarPessoa(Cadastro cadastro[], int *total, int *contadorId);
void listarPessoa (Cadastro cadastro[], int total);
void removerPessoa(Cadastro cadastro[], int *total);
void quickSort(Cadastro cadastro[], int esquerda, int direita);
void troca(Cadastro *a, Cadastro *b);
int particao(Cadastro cadastro[], int esquerda, int direita);
int particaoNome(Cadastro cadastro[], int esquerda, int direita);
void quickSortNome(Cadastro cadastro[], int esquerda, int direita);
void popularCadastros(Cadastro cadastro[], int *total, int*contadorId);


int main(int argc, char const *argv[]){
	
	setlocale(LC_ALL, "Portuguese");
	
	srand(time(NULL));
	
	Cadastro cadastro[MAX_CADASTRO];	
	int contadorId =1;
	int total = 0;

	int op;
	
	do{
		printf("Sistema de Cadastro \n");
		printf("1- Cadastrar pessoa \n");
		printf("2- Listar pessoas cadastradas \n");
		printf("3- Remover pessoa cadastrada \n");
		printf("4- Ordenar cadastros por ID \n");
		printf("5- Ordenar cadastros por nome \n");
		printf("6- Popular cadastros \n");
		printf("0- Sair do sistema \n");
		printf("Opção:");
		
		scanf("%d", &op);
		switch(op){
		case 1:
			cadastrarPessoa(cadastro, &total, &contadorId);			
			break;
		case 2:
			listarPessoa(cadastro, total);
		 	break;
		case 3:
			removerPessoa(cadastro, &total);
		 	break;
		case 4:
			
			if(total>1){
				quickSort(cadastro, 0, total - 1);
				printf("Cadastros ordenados!\n");
			}else{
				printf("Não há registros suficientes para ordenar");
			}
			break;	 
		case 5:
			if(total>1){
				quickSortNome(cadastro, 0, total - 1);
				printf("Cadastros ordenados!\n");
			}else{
				printf("Não há registros suficientes para ordenar");
			}
			break;
		case 6:
			popularCadastros(cadastro, &total, &contadorId);
			printf("Registros cadastrados com sucesso!\n");
			break;
		case 0:
			printf("Saindo do Sistema");
			break;
		default:
			printf("Opcao invalida\n");
		}
		
	} while(op != 0);

	return 0;
}

	void cadastrarPessoa(Cadastro cadastro[], int *total, int *contadorId){
		
		if (*total>=MAX_CADASTRO){
			printf("Limite de cadastros atingido. \n");
			return;		  		  		
		}
		cadastro[*total].id = *contadorId;
	
		printf("Informe o nome: ");
		scanf(" %[^\n]", cadastro[*total].nome);
	
		printf("informe o telefone: ");
		scanf(" %15[^\n]", cadastro[*total].telefone);
	
		printf("informe o endereço: ");
		scanf(" %254[^\n]", cadastro[*total].endereco);
		
		(*contadorId)++;
		(*total)++;
	}
	
	void listarPessoa(Cadastro cadastro[], int total){
		int i;
		if(total==0){
			printf("Não há cadastros no sistema \n");
			return;
		}
		for(i = 0; i < total; i++){
			printf("\nID: %d \n", cadastro[i].id);
			printf("Nome: %s \n", cadastro[i].nome);
			printf("Telefone: %s \n", cadastro[i].telefone);
			printf("Endereço: %s \n", cadastro[i].endereco);
		}
	}
	
	void removerPessoa(Cadastro cadastro[], int *total){
		int k;
		int i, j;
		int existe = 0;
		printf("insira o ID da Pessoa que deseja remover: ");
		scanf("%d", &k);
		
		for(i = 0; i< *total; i++){
			if(cadastro[i].id == k){
				existe = 1;
				
				for(j = i; j<*total - 1; j++){
					cadastro[j] = cadastro[j+1];
				}
				(*total)--;
				
				printf("Pessoa removida com sucesso");
				break;
			}	
		}
		if (!existe){
			printf("ID não encontrado. \n");
		}		
	}
	

//--------Quick Sort por ID-----------------------//
	
void troca(Cadastro *a, Cadastro *b){
	Cadastro temp = *a;
	*a = *b;
	*b = temp;
}

int particao(Cadastro cadastro[], int esquerda, int direita){
	
	//inicializar um pivo aleatório
	int indicePivo = esquerda + (rand() % (direita - esquerda +1));
	
	//colocar o pivo no começo
	troca(&cadastro[esquerda], &cadastro[indicePivo]);
	
	
	int p = cadastro[esquerda].id;
	int i = esquerda;
	int j = direita;
	
	while (i<j){
		
		while (i <= direita - 1  && cadastro[i].id <= p){
			i++;
		}
		
		while(j >= esquerda + 1  && cadastro[j].id > p){
			j--;
		}
		
		if(i<j){
			troca(&cadastro[i], &cadastro[j]);
		}
		
	}
	troca(&cadastro[esquerda], &cadastro[j]);
	return j;
}

void quickSort(Cadastro cadastro[], int esquerda, int direita){
	
	if(esquerda < direita){
		
		int pa = particao(cadastro, esquerda, direita);
		
		quickSort(cadastro, esquerda, pa - 1);
		quickSort(cadastro, pa + 1, direita);
	}
}

//--------Quick Sort por NOME-----------------------//



int particaoNome(Cadastro cadastro[], int esquerda, int direita){
	
	//inicializar um pivo aleatório
	int indicePivo = esquerda + (rand() % (direita - esquerda +1));
	
	//colocar o pivo no começo
	troca(&cadastro[esquerda], &cadastro[indicePivo]);
	
	char pivo[128];
	strcpy(pivo, cadastro[esquerda].nome);
	
	int i = esquerda;
	int j = direita;
	
	while (i<j){
		
		while (i <= direita - 1  && strcmp(cadastro[i].nome, pivo) <= 0){
			i++;
		}
		
		while(j >= esquerda + 1  && strcmp(cadastro[j].nome, pivo) > 0){
			j--;
		}
		
		if(i<j){
			troca(&cadastro[i], &cadastro[j]);
		}
		
	}
	troca(&cadastro[esquerda], &cadastro[j]);
	return j;
}
void quickSortNome(Cadastro cadastro[], int esquerda, int direita){
	
	if(esquerda < direita){
		
		int pa = particaoNome(cadastro, esquerda, direita);
		
		quickSortNome(cadastro, esquerda, pa - 1);
		quickSortNome(cadastro, pa + 1, direita);
	}
}

//--------Função para popular os cadastros---------

void popularCadastros(Cadastro cadastro[], int *total, int*contadorId){
	 char nomes[][128] = {
        "Carlos Silva",
        "Ana Souza",
        "Pedro Lima",
        "Juliana Costa",
        "Bruno Oliveira",
        "Fernanda Rocha",
        "Marcos Pereira",
        "Amanda Martins",
        "Lucas Almeida",
        "Camila Gomes"
    };
    
     char ruas[][255] = {
        "Rua das Flores",
        "Av. Brasil",
        "Rua Parana",
        "Rua XV de Novembro",
        "Av. Colombo",
        "Rua das Palmeiras",
        "Rua Rio Branco",
        "Rua Sao Paulo",
        "Av. Tiradentes",
        "Rua das Acacias"
    };
    
    int i;
    
    for(i=0; i<100 && *total<MAX_CADASTRO; i++){
    	
		cadastro[*total].id = (*contadorId)++;
		
		strcpy(cadastro[*total].nome, nomes[rand()%10]);
		
		sprintf(cadastro[*total].telefone, "44999%05d", rand()%100000);
		
		sprintf(cadastro[*total].endereco, "%s, %d", ruas[rand()%10], rand()%500 + 1);
		
		(*total)++;
	}
}