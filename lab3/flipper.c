#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>

#define MKDIR(path) (mkdir(path,0755)==0|| errno==EEXIST)

void fliplines(FILE *file, FILE *result_file)
{
    char *line=NULL;
    size_t len=0;
    ssize_t read;
    while((read=getline(&line,&len,file))!=-1)
    {   
        int i=0;
        int j=read-2;
        while(i<j)
        {
            char temp=line[i];
            line[i]=line[j];
            line[j]=temp;
            i++;
            j--;
        }    
        
        fprintf(result_file, "%s", line);
    }
    free(line);

    
}


void flipper(char *path, char *result_path)
{
    DIR *dir=opendir(path);
    if(dir==NULL)
    {
        printf("Nie można otworzyć folderu\n");
        return;
    }
    struct dirent *entry;

    struct stat st;

    if(stat(result_path, &st)==-1)
    {
        if(!MKDIR(result_path))
        {
            printf("Nie można utworzyć folderu wynikowego\n");
            return;
        }
        
    }

    while((entry=readdir(dir))!=NULL)
    {
        if(entry->d_type==DT_REG)
        {
            
            const char *ext=strrchr(entry->d_name, '.');
            if(ext!=NULL && strcmp(ext,".txt")==0 )
            {
                char *full_path=malloc(strlen(path)+strlen(entry->d_name)+2);
                strcpy(full_path, path);
                strcat(full_path, "/");
                strcat(full_path, entry->d_name);

                FILE *file=fopen(full_path, "r");

              

                char *result_full_path=malloc(strlen(result_path)+strlen(entry->d_name)+2);
                strcpy(result_full_path, result_path);
                strcat(result_full_path, "/");
                strcat(result_full_path, entry->d_name);


                FILE *result_file=fopen(result_full_path, "w");
                fliplines(file, result_file);

                free(full_path);
                free(result_full_path);
                
                fclose(file);
                fclose(result_file);
                
            }
        }
        else if(entry->d_type==DT_DIR)
        {
            if(strcmp(entry->d_name, ".")!=0 && strcmp(entry->d_name, "..")!=0)
            {
                char *subdir_path=malloc(strlen(path)+strlen(entry->d_name)+2);
                strcpy(subdir_path, path);
                strcat(subdir_path, "/");
                strcat(subdir_path, entry->d_name);
                char *subdir_result_path=malloc(strlen(result_path)+strlen(entry->d_name)+2);
                strcpy(subdir_result_path, result_path);
                strcat(subdir_result_path, "/");
                strcat(subdir_result_path, entry->d_name);
                flipper(subdir_path, subdir_result_path);
                free(subdir_path);
                free(subdir_result_path);

            }
            
        }
    }
   

    closedir(dir);
 
    

}



int main()
{
    char path[256];
    printf("Podaj scieżke do folderu: ");
    scanf("%s", path);
    printf("Podaj sieżke wynikową: ");
    char result_path[256];
    scanf("%s", result_path);
    flipper(path, result_path);
    return 0;
}