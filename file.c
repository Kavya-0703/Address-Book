#include <stdio.h>
#include <stdlib.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE* fp;
    fp = fopen("contacts.txt","w");
    if(fp ==NULL){
        printf("Error Opening  file\n");
    }
    fprintf(fp, "#%d\n", addressBook->contactCount);

    for(int i=0; i<addressBook->contactCount; i++){
        fprintf(fp, "%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    fclose(fp);
    exit(0);
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE* fp; char* fileName = "contacts.txt";
    fp = fopen(fileName,"r");
    if(fp==NULL){
        fprintf(stderr, "Can't access file \"%s\"!",fileName);
    }
    fscanf(fp,"#%d\n",&addressBook->contactCount);
    for(int i=0;i<addressBook->contactCount;i++){
        fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);
}