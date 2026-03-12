#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LENGTH 1024

/*
 * SyslogNode: Çift yönlü bağlı liste düğüm yapısı.
 */
typedef struct SyslogNode {
    char logMessage[MAX_LOG_LENGTH]; 
    struct SyslogNode* prevNode;     
    struct SyslogNode* nextNode;     
} SyslogNode;

/*
 * DoubleLinkedList: Bağlı listenin kontrol yapısı.
 */
typedef struct {
    SyslogNode* head; 
    SyslogNode* tail; 
} DoubleLinkedList;

// Yeni düğüm oluşturma
SyslogNode* createNode(const char* logLine) {
    SyslogNode* newNode = (SyslogNode*)malloc(sizeof(SyslogNode));
    if (newNode == NULL) {
        printf("Bellek tahsisi basarisiz oldu!\n");
        exit(EXIT_FAILURE);
    }
    
    strncpy(newNode->logMessage, logLine, MAX_LOG_LENGTH - 1);
    newNode->logMessage[MAX_LOG_LENGTH - 1] = '\0'; 
    
    newNode->prevNode = NULL;
    newNode->nextNode = NULL;
    
    return newNode;
}

// Listeye sondan ekleme yapma (Kronolojik ilerleme)
void appendLog(DoubleLinkedList* list, const char* logLine) {
    SyslogNode* newNode = createNode(logLine);
    
    if (list->head == NULL) {
        list->head = newNode;
        list->tail = newNode;
    } else {
        list->tail->nextNode = newNode;
        newNode->prevNode = list->tail;
        list->tail = newNode; 
    }
}

// Çift Yönlü Bağlı Listenin Avantajı: Sondan başa doğru okuma
void printLogsReverse(DoubleLinkedList* list, int limit) {
    SyslogNode* current = list->tail;
    int count = 0;
    
    printf("\n--- EN YENI %d SISTEM GUNLUGU (Sondan Basa) ---\n", limit);
    while (current != NULL && count < limit) {
        printf("[Log %d]: %s", count + 1, current->logMessage);
        current = current->prevNode;
        count++;
    }
    printf("----------------------------------------------\n");
}

// Belleği temizleme
void freeList(DoubleLinkedList* list) {
    SyslogNode* current = list->head;
    SyslogNode* temp;
    
    while (current != NULL) {
        temp = current;
        current = current->nextNode;
        free(temp);
    }
    list->head = NULL;
    list->tail = NULL;
}

int main() {
    DoubleLinkedList syslogList = {NULL, NULL};
    
    // DEV-C++ / WINDOWS ICIN GUNCELLEME:
    // Windows'ta Linux syslog dosyasi olmadigi icin ayni klasordeki ornek bir metin dosyasini okuyoruz.
    FILE* file = fopen("syslog_ornek.txt", "r");
    if (file == NULL) {
        printf("Hata: 'syslog_ornek.txt' dosyasi bulunamadi!\n");
        printf("Lutfen C dosyasini kaydettiginiz klasore 'syslog_ornek.txt' adinda bir dosya olusturun ve icine yazi yazin.\n");
        system("pause"); // Dev-C++ konsolunun hemen kapanmamasi icin
        return EXIT_FAILURE;
    }

    char buffer[MAX_LOG_LENGTH];
    int readLineCount = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        appendLog(&syslogList, buffer);
        readLineCount++;
    }
    fclose(file);

    printf("Toplam %d adet syslog basariyla cift yonlu bagli listeye aktarildi.\n", readLineCount);

    // Son 10 logu yazdiralim
    printLogsReverse(&syslogList, 10);

    freeList(&syslogList);
    
    printf("\nIslem tamamlandi. Cikmak icin bir tusa basin...\n");
    system("pause"); // Dev-C++ konsolunun ekranda kalmasini saglar
    
    return EXIT_SUCCESS;
}
