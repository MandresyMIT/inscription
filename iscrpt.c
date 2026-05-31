/*===================================================================================================
 * file: L1_list.txt
 * 	L2...
 * 	.
 * 	.
 * 	.
 * 	M2_list.txt
 * Type Struct Info: name chaine, birth chaine (jj/mm/aaaa), adresse chaine
 * Type struct Date: jj entier, mm entier , aaaa entier
 * Type struct Student: name chaine , birth struct Date, adresse chaine
 * FONCTION:
 *
 * --inscrire:
 *  1-demande le niveau =>quel fichier utiliser?
 *  2-demande nom, date de naissance, adresse
 *  3-confirmation d'inscription : save ou modify
 *  4-affichage message succes ou erreur
 *  ALGORITHME:
 *  VARIABLE
 *  info de type struct Info
 *  niveau chaine de caractere
 *  choix
 *  *f de type fichier
 *  DEBUT
 *  Afficher "Quel est ton niveau?"
 *  LIRE (niveau)
 *  SI (niveau = "L1") ALORS
 *  	f=ouvrir_fihcier: "L1_list.txt", mode: "lecture_ecriture"
 *  SINON
 *  	SI (niveau = "L2") ALORS
 *      	f=ouvrir_fihcier: "L2_list.txt", mode: "lecture_ecriture"
 *      SINON
 *      	SI (niveau = "L3") ALORS
 *	  	      f=ouvrir_fihcier: "L3_list.txt", mode: "lecture_ecriture"
 *	  	SINON
 *	  		SI (niveau = "M1") ALORS
 *      			f=ouvrir_fihcier: "M1_list.txt", mode: "lecture_ecriture"
 *      		SINON
 *      			SI (niveau = "M2") ALORS
 *				      f=ouvrir_fihcier: "M2_list.txt", mode: "lecture_ecriture"
 *				SINON
 *					AFFICHER "Entrer un niveau valide: L1 . M2"
 *					SORTIR
 *				FINSI
 *			FINSI
 *		FINSI
 *	FINSI
 *  FINSI
 *  AFFICHER "Entrer votre nom:"
 *  LIRE (info.name)
 *  AFFICHER "Entrer votre date de naissance en format jj/mm/aaaa:"
 *  LIRE (info.birth)
 *  AFFICHER "Entrer votre adresse:"
 *  LIRE (info.adress)
 *  AFFIHCER "nom:"info.name "date de naissance:"info.birth "adresse:"info.adress
 *  AFFICHER "Voulez-vous sauvegarder ces informations(Y/N):"
 *  LIRE (choice)
 *  SI (CHOICE= 'Y') ALORS
 *  	AFFICHER_DANS_FICHIER : f, "nom:"student.name  "date de naissance:"birth.student  "adresse:"adress.student  "**********"
 *  	AFFICHER "Succes de votre inscription" 
 *  SINON
 *  	SI (CHOICE= 'N') ALORS
 *  		AFFIHCER "Inscription annule"
 *  	SINON
 *  		AFFIHCER "Option invalide, Y pour sauvegarder, N pour annuler"
 *  	FINSI
 *  FINSI
 * 
 * --affihcer
 *  1-Demande quelle liste afficher: L1 L2 L3 M1 M2 TOUS
 *  2-fonction qui recupere les donnees
*   3-fonction qui affiche les donnees
*   student
*
* --trier
*  1-demande quelle liste trier
*  2-demande l option de triage (par nom, par date de naissance, par adresse) 
   
 *
 *
 *  
 *
 *
 *
 *

	

 *

 *  	
 *
 *==================================================================================================
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
	int jj;
	int mm;
	int aaaa;
} Date;
typedef struct
{
	char name[100];
	char birth[11];
	char adress[50];
} Info;

typedef struct
{
	char name[100];
	Date birth;
	char adress[50];
} Student;

FILE* ouvrir(char *nom, char *mode)
{
	FILE *f;
	f=fopen(nom,mode);
	if (f==NULL)
        {
                printf ("Erreur de chargement de fichier. Reesayer\n");
                exit (0);
        }
	return f;
}
void wfu(char *choice, char *filename)
{
	 if(strcmp(choice, "L1")==0)
        {
		strcpy(filename, "L1_list.txt");
               
        }
        else if(strcmp(choice, "L2")==0)
        {
                strcpy(filename,"L2_list.txt");
        }
        else if(strcmp(choice, "L3")==0)
        {
                strcpy(filename, "L3_list.txt");
        }
        else  if(strcmp(choice, "M1")==0)
        {
                strcpy(filename, "M1_list.txt");
        }
        else if(strcmp(choice, "M2")==0)
        {
                strcpy(filename,"M2_list.txt");
        }
        else 
        {
                printf("Niveau non reconnu");
                exit(0);
	}
}



void recupere(FILE *f, Student *self, int *taille)
{
	int i=0;
	while((fscanf(f,"Nom:%[^\n]\n"
                 "Date de naissance:%d/%d/%d\n"
                 "Adresse:%[^\n]\n\n", self[i].name,&self[i].birth.jj, &self[i].birth.mm, &self[i].birth.aaaa,self[i].adress)==5)&&(i<100))
	{
		i++;
	}
	*taille=i;
}	

void printab(Student *self, int taille)
{
	int i;
	for(i=0; i<taille; i++)
	{
		printf("Nom:%s\n"
                 "Date de naissance:%d/%d/%d\n"
                 "Adresse:%s\n\n", self[i].name,self[i].birth.jj, self[i].birth.mm, self[i].birth.aaaa, self[i].adress);
	}
}

void afficher()
{
	FILE *f;
	int taille;
	char filename[30];
	Student student[100];
	char niveau[5];
	printf("Quelle liste voulez-vous affihcer?(L1->M2: ");
	scanf("%s",niveau); 
        wfu(niveau,filename);
	f=ouvrir(filename,"r+");
	recupere(f,student, &taille);
	printab(student, taille);
	fclose(f);
}

void trier()
{
	FILE *f;
        int taille;
        char filename[30];
        Student student[100];
        char niveau[5];
        printf("Quelle liste voulez-vous trier?(L1->M2: ");
        scanf("%s",niveau);
        wfu(niveau,filename);
        f=ouvrir(filename,"r+");
        recupere(f,student, &taille);
	printf("Entrer l'option de triage: NOM/AGE \n");
	char choice[4];
	scanf("%s", choice);
	 Student temp;
        if(strcmp(choice,"NOM")==0)
	{
		for(int i=0; i<taille-1; i++)
		{
			for(int j=i+1; j<taille; j++)
			{
				if(strcmp(student[i].name, student[j].name)>0)
				{
					temp=student[i];
					student[i]=student[j];
					student[j]=temp;
				}
			}
		}
	}
	else if(strcmp(choice,"AGE")==0)
	{
		 for(int i=0; i<taille-1; i++)
                {
                        for(int j=i+1; j<taille; j++)
                        {
				if((student[i].birth.aaaa>student[j].birth.aaaa) || 
	((student[i].birth.aaaa==student[j].birth.aaaa) && (student[i].birth.mm>student[j].birth.mm)) ||
	((student[i].birth.aaaa==student[j].birth.aaaa) && (student[i].birth.mm==student[j].birth.mm)&&(student[i].birth.jj>student[j].birth.jj)))
				{
					 temp=student[i];
                                        student[i]=student[j];
                                        student[j]=temp;

				}
			}
		}
	}
	else
	{
		printf("Option invalide\n");
	}
	printab(student,taille);
}




	       
					   

					



    

void inscrire()
{
	FILE *f;
	Info info;
	char filename[30];
	printf("Quel est votre niveau?: ");
	char niveau[3];
	scanf("%s", niveau);
	wfu(niveau, filename);
	f=ouvrir(filename,"a+");	
	printf("Entrer votre nom: ");
	scanf(" %[^\n]", info.name);
	printf("Entrer votre date de naissance au format jj/mm/aaaa: ");
        scanf("%s", info.birth);
	printf("Entrer votre adresse: ");
        scanf(" %[^\n]", info.adress);
	printf("Voulez-vous sauvegarder ces informations(Y/N)?:\n");
	printf("*****************************\n"
	       "Nom:%s\n"
               "Date de naissance:%s\n"
               "Adresse:%s\n"
	       "******************************\n", info.name, info.birth, info.adress);
	char choice[2];
	scanf("%s", choice);
	int code_retour;
	switch (choice[0])
	{	
		case 'Y':
			code_retour=fprintf(f, "Nom:%s\n"
						"Date de naissance:%s\n"
						"Adresse:%s\n\n", info.name, info.birth, info.adress);
			if (code_retour>0)
			{
				printf("Inscription reussie!!\n");
			}
			else
			{
				printf("Erreur lors de l'inscritption. Reesayer");
				exit(0);
			}
			break;
		case 'N':
			printf("Inscription annulee\n");
			break;
		default:
			printf("Option invalide. Y pour sauvegarder, N pour annuler\n");
			exit(0);
			break;
	}
	fclose(f);

}
			
int main()
{

	trier();
	return(0);
}	






		

