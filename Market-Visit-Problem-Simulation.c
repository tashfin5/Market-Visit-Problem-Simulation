#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define max_customer 3

typedef struct {
  int market_stock;
  int online_stock;
  pthread_mutex_t lock;
} Inventory;

sem_t vase_sem;
Inventory inv;

int alice_visit_market = 0;
int alice_search_online = 0;
int alice_attempt_purchase = 0;

void* sync_inventory(void* arg) {
  pthread_mutex_lock(&inv.lock);
  inv.online_stock = inv.market_stock;
  printf("\nOnline stock updated to %d\n\n", inv.online_stock);
  pthread_mutex_unlock(&inv.lock);
  sleep(3);
  return NULL;
}

void* alice_decision(void* arg) {
  if(alice_visit_market) {
    printf("Alice visited the market and saw the vase.\n");
  } 
  else {
    printf("Alice did not visit the market.\n");
  }

  if(!alice_search_online) {
    printf("Alice did not search for the vase online.\n");
    return NULL;
  }
  else {
    printf("Alice searches for the vase online.\n");
  }
      
  if(!alice_attempt_purchase) {
    printf("Alice found the vase online but decides not to buy.\n");
    return NULL;
  }
    
  sem_wait(&vase_sem);
  pthread_mutex_lock(&inv.lock);
    
  if(inv.online_stock > 0) {
    inv.online_stock--;
    printf("Alice bought the vase.\n\n");
    pthread_mutex_unlock(&inv.lock);
    sem_post(&vase_sem);
    return NULL;
  }
  
  pthread_mutex_unlock(&inv.lock);
  sem_post(&vase_sem);
  
  printf("Vase out of stock.\n\n");
  
  return NULL;
}

void* customer_attempt(void* arg) {
  int id = *((int*)arg);
  sleep(2);
  
  sem_wait(&vase_sem);
  pthread_mutex_lock(&inv.lock);
  
  if(inv.online_stock > 0) {
    inv.online_stock--;
    printf("CUSTOMER %d - bought the vase.\n", id);
  } 
  else {
    printf("CUSTOMER %d - vase out of stock.\n", id);
  }

  pthread_mutex_unlock(&inv.lock);
  sem_post(&vase_sem);
  return NULL;
}

int main() {
  printf("Enter number of vases in the market: ");
  scanf("%d", &inv.market_stock);
  printf("Enter number of vases available online: ");
  scanf("%d", &inv.online_stock);

  printf("Does Alice visit the market? (1 = yes, 0 = no): ");
  scanf("%d", &alice_visit_market);
  printf("Does Alice search online? (1 = yes, 0 = no): ");
  scanf("%d", &alice_search_online);
  printf("Does Alice attempt to buy the vase online? (1 = yes, 0 = no): ");
  scanf("%d", &alice_attempt_purchase);
  
  pthread_mutex_init(&inv.lock, NULL);
  sem_init(&vase_sem, 0, 1);
  
  pthread_t alice_thread, sync_thread, customer_thread[max_customer];
  
  int customerID[max_customer];
  
  pthread_create(&sync_thread, NULL, sync_inventory, NULL);
  pthread_create(&alice_thread, NULL, alice_decision, NULL);
  
  for(int i = 0; i < max_customer; i++) {
    customerID[i] = i+1;
    pthread_create(&customer_thread[i], NULL, customer_attempt, &customerID[i]);
  }
  
  pthread_join(alice_thread, NULL);
  for(int i = 0; i < max_customer; i++) {
  pthread_join(customer_thread[i], NULL);
  }
  
  pthread_join(sync_thread, NULL);
  
  sem_destroy(&vase_sem);
  pthread_mutex_destroy(&inv.lock);
  printf("\nSimulation Complete.\n");
  return 0;
}
