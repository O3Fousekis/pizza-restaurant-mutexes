#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include "p3220289-p3220059-pizza.h"


typedef struct order_args{
    unsigned int seed;
    int id;
} ORDER_ARGS;

pthread_mutex_t mutex_tel;
pthread_cond_t cond_tel;

pthread_mutex_t mutex_cook;
pthread_cond_t cond_cook;

pthread_mutex_t mutex_oven;
pthread_cond_t cond_oven;

pthread_mutex_t mutex_delivery;
pthread_cond_t cond_delivery;

pthread_mutex_t mutex_output;
pthread_mutex_t mutex_stats;


int total_sales_margherita=0,total_sales_peperoni=0,total_sales_special=0;
int total_income=0,suc_orders=0,failed_orders=0;
double total_cooling_time=0,total_service_time=0;
double max_cooling_time=0,max_service_time=0;
double order_duration,cooling_time;
int Ntel=tel;
int Ncook=cook;
int Noven=oven;
int Ndeliverer=deliverer;


void *order(void *args) {


    ORDER_ARGS *orderArgs = (ORDER_ARGS *) args;
    int oid = orderArgs -> id;
    unsigned int seed = orderArgs -> seed;
    
    int call_time,rc,pizza_amount,payment_time,delivery_time,income; 
    double random_probability;

    struct timespec start_time;
    clock_gettime(CLOCK_REALTIME,&start_time);

    call_time=random_number(seed,Torderlow,Torderhigh);
    sleep(call_time);

    rc = pthread_mutex_lock(&mutex_tel);
    if (rc != 0) {	
        printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
        pthread_exit(&rc);
    }
    
    while(Ntel==0){

        rc=pthread_mutex_lock(&mutex_output);
        if (rc != 0) {	
            printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
            pthread_exit(&rc);
        }

        printf("All operators are busy, order %d please wait! Blocked...\n", oid);
        
        rc=pthread_mutex_unlock(&mutex_output);
        if (rc != 0) {	
            printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
            pthread_exit(&rc);
        }

        rc=pthread_cond_wait(&cond_tel, &mutex_tel);
        if (rc != 0) {	
			printf("ERROR: return code from pthread_cond_wait() is %d\n", rc);
			pthread_exit(&rc);
		}   

    }

    rc=pthread_mutex_lock(&mutex_output);
    if (rc != 0) {	
        printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
        pthread_exit(&rc);
    }

    printf("Call started for order %d!\n", oid);

    rc=pthread_mutex_unlock(&mutex_output);
    if (rc != 0) {	
        printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
        pthread_exit(&rc);
    }

    Ntel--;

    rc = pthread_mutex_unlock(&mutex_tel);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
		pthread_exit(&rc);
	}

    pizza_amount = random_number(seed,Norderlow,Norderhigh);

    payment_time=random_number(seed,Tpaymentlow,Tpaymenthigh);
    sleep(payment_time);
    
    random_probability = (double)rand_r(&seed)/(double)RAND_MAX;

    if(random_probability<Pfail){

        rc=pthread_mutex_lock(&mutex_output);
        if (rc != 0) {	
            printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
            pthread_exit(&rc);
        }

        printf("Order %d has been canceled\n", oid);

        pthread_mutex_unlock(&mutex_output);
        if (rc != 0) {
            printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
            pthread_exit(&rc);
        }

        pthread_mutex_lock(&mutex_tel);
        if (rc != 0) {	
            printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
            pthread_exit(&rc);
        }

        Ntel++;
        pthread_cond_signal(&cond_tel);

        pthread_mutex_unlock(&mutex_tel);
        if (rc != 0) {	
		    printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
            pthread_exit(&rc);
        }

        rc=pthread_mutex_lock(&mutex_stats);
        if (rc != 0) {	
            printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
            pthread_exit(&rc);
        }

        failed_orders++;

        rc=pthread_mutex_unlock(&mutex_stats);
        if (rc != 0) {	
            printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
		    pthread_exit(&rc);    
        }
        
        pthread_exit(NULL);
    }
    rc=pthread_mutex_lock(&mutex_output);
    if (rc != 0) {	
        printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
        pthread_exit(&rc);
    }

    printf("Order %d has been registered!\n",oid);
    
    rc=pthread_mutex_unlock(&mutex_output);
    if (rc != 0) {	
        printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
        pthread_exit(&rc);
    }

     rc=pthread_mutex_lock(&mutex_tel);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
		pthread_exit(&rc);
	}

    Ntel++;

    rc=pthread_cond_signal(&cond_tel);

    if (rc != 0) {	
		printf("ERROR: return code from pthread_cond_signal() is %d\n", rc);
		pthread_exit(&rc);
    }	
    
    rc=pthread_mutex_unlock(&mutex_tel);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
		pthread_exit(&rc);
	}


    income=0;
    float pizza_type;
    for(int i=0; i<pizza_amount; i++){

        pizza_type= (float)rand_r(&seed)/(float)RAND_MAX;
        if(pizza_type<Pm){//Margherita
            income += Cm;

            rc=pthread_mutex_lock(&mutex_stats);
            if (rc != 0) {	
                printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
                pthread_exit(&rc);
            }

            total_sales_margherita++;

            rc=pthread_mutex_unlock(&mutex_stats);
            if (rc != 0) {	
                printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
                pthread_exit(&rc);
            }
        }
        else if(pizza_type<Pm+Pp){//Peperoni
            income += Cp;

            rc=pthread_mutex_lock(&mutex_stats);
            if (rc != 0) {	
                printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
                pthread_exit(&rc);
            }

            total_sales_peperoni++;

            rc=pthread_mutex_unlock(&mutex_stats);
            if (rc != 0) {	
                printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
                pthread_exit(&rc);
            }
        }
        else { // Special
            income += Cs;

            rc=pthread_mutex_lock(&mutex_stats);
            if (rc != 0) {	
                printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
                pthread_exit(&rc);
            }

            total_sales_special++;

            rc=pthread_mutex_unlock(&mutex_stats);
            if (rc != 0) {	
                printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
                pthread_exit(&rc);
            }
        }
    }

    rc=pthread_mutex_lock(&mutex_cook);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
		pthread_exit(&rc);
	}

    while(Ncook==0){

        rc=pthread_mutex_lock(&mutex_output);
        if (rc != 0) {	
            printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
            pthread_exit(&rc);
        }

        printf("All cooks are busy, order %d is waiting for preparation.\n", oid);
        
        rc=pthread_mutex_unlock(&mutex_output);
        if (rc != 0) {	
            printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
            pthread_exit(&rc);
        }

        rc=pthread_cond_wait(&cond_cook, &mutex_cook);
        if (rc != 0) {
            printf("ERROR: return code from pthread_cond_wait() is %d\n", rc);
            pthread_exit(&rc);
        }
    }

    rc=pthread_mutex_lock(&mutex_output);
    if (rc != 0) {	
        printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
        pthread_exit(&rc);
    }

    printf("Pizzas are prepared for order %d!\n",oid);
    
    rc=pthread_mutex_unlock(&mutex_output);
    if (rc != 0) {	
        printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
        pthread_exit(&rc);
    }

    Ncook--;

    rc=pthread_mutex_unlock(&mutex_cook);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
		pthread_exit(&rc);
	}

    sleep(Tprep*pizza_amount);

    rc=pthread_mutex_lock(&mutex_oven);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
		pthread_exit(&rc);
	}

    while(Noven<pizza_amount){

        rc=pthread_mutex_lock(&mutex_output);
        if (rc != 0) {	
            printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
            pthread_exit(&rc);
        }

        printf("Ovens are busy, order %d is waiting for baking.\n", oid);
        
        rc=pthread_mutex_unlock(&mutex_output);
        if (rc != 0) {	
            printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
            pthread_exit(&rc);
        }

        rc=pthread_cond_wait(&cond_oven, &mutex_oven);
        if (rc != 0) {	
			printf("ERROR: return code from pthread_cond_wait() is %d\n", rc);
			pthread_exit(&rc);
		}   
    }
    rc=pthread_mutex_lock(&mutex_output);
    if (rc != 0) {	
        printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
        pthread_exit(&rc);
    }

    printf("Pizzas are baked for order %d.\n",oid);

    rc=pthread_mutex_unlock(&mutex_output);
    if (rc != 0) {	
        printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
        pthread_exit(&rc);
    }

    Noven -= pizza_amount;

    rc=pthread_mutex_unlock(&mutex_oven);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
		pthread_exit(&rc);
	}

    rc=pthread_mutex_lock(&mutex_cook);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
		pthread_exit(&rc);
	}

    Ncook++;

    rc=pthread_cond_signal(&cond_cook);

    if (rc != 0) {	
    printf("ERROR: return code from pthread_cond_signal() is %d\n", rc);
    pthread_exit(&rc);
    }	

    rc=pthread_mutex_unlock(&mutex_cook);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
		pthread_exit(&rc);
	}


    sleep(Tbake);

    struct timespec bake_time;
    clock_gettime(CLOCK_REALTIME,&bake_time);

    rc = pthread_mutex_lock(&mutex_delivery);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
		pthread_exit(&rc);
	}

    while(Ndeliverer==0){
        rc=pthread_mutex_lock(&mutex_output);
        if (rc != 0) {	
            printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
            pthread_exit(&rc);
        }

        printf("All deliverers are busy,order %d is wating for packing\n",oid);

        rc=pthread_mutex_unlock(&mutex_output);
        if (rc != 0) {	
            printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
            pthread_exit(&rc);
        }

        rc=pthread_cond_wait(&cond_delivery, &mutex_delivery);
        if (rc != 0) {
            printf("ERROR: return code from pthread_cond_wait() is %d\n", rc);
            pthread_exit(&rc);
        }
    }
    rc=pthread_mutex_lock(&mutex_output);
    if (rc != 0) {	
        printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
        pthread_exit(&rc);
    }

    printf("Pizzas are packaged for order %d\n",oid);

    rc=pthread_mutex_unlock(&mutex_output);
    if (rc != 0) {	
        printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
        pthread_exit(&rc);
    }

    Ndeliverer--;

    rc=pthread_mutex_unlock(&mutex_delivery);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
		pthread_exit(&rc);
	}

    rc=pthread_mutex_lock(&mutex_oven);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
		pthread_exit(&rc);
	}
    
    Noven += pizza_amount;

    rc=pthread_cond_signal(&cond_oven);

    if (rc != 0) {	
    printf("ERROR: return code from pthread_cond_signal() is %d\n", rc);
    pthread_exit(&rc);
    }	
    
    rc=pthread_mutex_unlock(&mutex_oven);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
		pthread_exit(&rc);
	}

    sleep(Tpack*pizza_amount);

    struct timespec pack_end_time;
    clock_gettime(CLOCK_REALTIME, &pack_end_time);
    double preparation_time = pack_end_time.tv_sec-start_time.tv_sec;

    rc=pthread_mutex_lock(&mutex_output);
     if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
		pthread_exit(&rc);
	}

    printf("Order %d got prepared in %.2f minutes.\n",oid,(preparation_time/60));

    rc=pthread_mutex_unlock(&mutex_output);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
		pthread_exit(&rc);
    }

    delivery_time=random_number(seed,Tdellow,Tdelhigh);
    sleep(delivery_time);
    
    struct timespec del_time;
    clock_gettime(CLOCK_REALTIME, &del_time);
    
    order_duration = del_time.tv_sec - start_time.tv_sec;

    cooling_time = del_time.tv_sec-bake_time.tv_sec;
    
    rc=pthread_mutex_lock(&mutex_output);
     if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
		pthread_exit(&rc);
	}

    printf("Order %d delivered in %.2f minutes.\n",oid,(order_duration/60));

    rc=pthread_mutex_unlock(&mutex_output);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
		pthread_exit(&rc);
	}

    sleep(delivery_time);

    rc=pthread_mutex_lock(&mutex_delivery);

    if (rc != 0) {
		printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
		pthread_exit(&rc);
	}
    
    Ndeliverer++;
    
    rc=pthread_cond_signal(&cond_delivery);
    
    if (rc != 0) {	
    printf("ERROR: return code from pthread_cond_signal() is %d\n", rc);
    pthread_exit(&rc);
    }	
    
    rc=pthread_mutex_unlock(&mutex_delivery);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
		pthread_exit(&rc);
	}


    rc=pthread_mutex_lock(&mutex_stats);
     if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_lock() is %d\n", rc);
		pthread_exit(&rc);
	}

    total_income += income;
    suc_orders++;
    total_service_time += order_duration;
    if(total_service_time > max_service_time){
        max_service_time = total_service_time;
    }
    total_cooling_time += cooling_time;
    if(total_cooling_time>max_cooling_time){
        max_cooling_time = total_cooling_time;
    }
    rc=pthread_mutex_unlock(&mutex_stats);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_unlock() is %d\n", rc);
		pthread_exit(&rc);
	}

    pthread_exit(NULL);
}

int random_number(unsigned int seed,int low, int high){
    return rand_r(&seed) % (high-low+1) + low;
}

int main(int argc, char *argv[] ) {
    int Ncust, rc;
    unsigned int seed;
   
    if(argc != 3){
        printf("Error, Usage: <number of customers>, <seed>\n");
        exit(-1);
    }

    Ncust=atoi(argv[1]);
    seed=atoi(argv[2]);

    if(Ncust <= 0){
        printf("ERROR: the number of threads to run should be a positive number. Current number given %d.\n", Ncust);
		exit(-1);
    }

    pthread_t *customers;
    customers =malloc(Ncust * sizeof(pthread_t));
    if(customers == NULL){
        printf("Not enough memory!\n");
        return -1;
    }

    ORDER_ARGS *orderArgs = malloc(Ncust * sizeof(ORDER_ARGS));
    if(orderArgs == NULL) {
        printf("Not enough memory!\n");
        return -1;
    }

    rc=pthread_mutex_init(&mutex_tel, NULL);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_init() is %d\n", rc);
		exit(-1);
	}
    rc=pthread_cond_init(&cond_tel,NULL);
    if (rc != 0) {
    	printf("ERROR: return code from pthread_cond_init() is %d\n", rc);
       	exit(-1);
	}

    rc=pthread_mutex_init(&mutex_cook, NULL);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_init() is %d\n", rc);
		exit(-1);
	}
    
    rc=pthread_cond_init(&cond_cook,NULL);
    if (rc != 0) {
    	printf("ERROR: return code from pthread_cond_init() is %d\n", rc);
       	exit(-1);
	}

    rc=pthread_mutex_init(&mutex_oven, NULL);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_init() is %d\n", rc);
		exit(-1);
	}
    rc=pthread_cond_init(&cond_oven, NULL);
    if (rc != 0) {
    	printf("ERROR: return code from pthread_cond_init() is %d\n", rc);
       	exit(-1);
	}

    rc=pthread_mutex_init(&mutex_delivery, NULL);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_init() is %d\n", rc);
		exit(-1);
	}
    rc=pthread_cond_init(&cond_delivery, NULL);
    if (rc != 0) {
    	printf("ERROR: return code from pthread_cond_init() is %d\n", rc);
       	exit(-1);
	}

    rc=pthread_mutex_init(&mutex_output, NULL);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_init() is %d\n", rc);
		exit(-1);
	}

    rc=pthread_mutex_init(&mutex_stats, NULL);
    if (rc != 0) {	
		printf("ERROR: return code from pthread_mutex_init() is %d\n", rc);
		exit(-1);
	}
    
    for(int i=0; i<Ncust; i++){
        orderArgs[i].id = i+1;
        orderArgs[i].seed = seed;
        rc=pthread_create(&customers[i], NULL, order, &orderArgs[i]);

        if(rc != 0){
            printf("Error: return code from pthread_create is %d\n",rc);
            exit(-1);
        }
    }

    void *status;
	for (int i=0; i < Ncust; i++) {
		rc = pthread_join(customers[i], &status);
		
		if (rc != 0) {
			printf("ERROR: return code from pthread_join() is %d\n", rc);
			exit(-1);		
		}

	}

	free(customers);
    free(orderArgs);

    rc=pthread_mutex_destroy(&mutex_tel);
    if (rc != 0) {
   		printf("ERROR: return code from pthread_mutex_destroy() is %d\n", rc);
      		exit(-1);
	}
    rc=pthread_cond_destroy(&cond_tel);
    if (rc != 0) {
		printf("ERROR: return code from pthread_cond_destroy() is %d\n", rc);
		exit(-1);		
	}

    rc=pthread_mutex_destroy(&mutex_cook);
    if (rc != 0) {
   		printf("ERROR: return code from pthread_mutex_destroy() is %d\n", rc);
      		exit(-1);
	}
    rc=pthread_cond_destroy(&cond_cook);
    if (rc != 0) {
		printf("ERROR: return code from pthread_cond_destroy() is %d\n", rc);
		exit(-1);		
	}

    rc=pthread_mutex_destroy(&mutex_oven);
    if (rc != 0) {
   		printf("ERROR: return code from pthread_mutex_destroy() is %d\n", rc);
      		exit(-1);
	}
    rc=pthread_cond_destroy(&cond_oven);
    if (rc != 0) {
		printf("ERROR: return code from pthread_cond_destroy() is %d\n", rc);
		exit(-1);		
	}

    rc=pthread_mutex_destroy(&mutex_delivery);
    if (rc != 0) {
   		printf("ERROR: return code from pthread_mutex_destroy() is %d\n", rc);
      		exit(-1);
	}
    rc=pthread_cond_destroy(&cond_delivery);
    if (rc != 0) {
		printf("ERROR: return code from pthread_cond_destroy() is %d\n", rc);
		exit(-1);		
	}
    printf("-------------------------------------------\n");
    printf("Total income: %d Euros\n", total_income);
    printf("Total sales of Margherita: %d\n", total_sales_margherita);
    printf("Total sales of Peperoni: %d\n", total_sales_peperoni);
    printf("Total sales of Special: %d\n", total_sales_special);
    printf("Successful orders: %d\n", suc_orders);
    printf("Failed orders: %d\n", failed_orders);
    printf("Average service time: %.2f minutes\n", total_service_time/suc_orders/60);
    printf("Max service time: %.2f minutes\n", max_service_time/60);
    printf("Average cooling time: %.2f minutes\n", total_cooling_time/suc_orders/60);
    printf("Max cooling time: %.2f minutes\n", max_cooling_time/60);
    printf("-------------------------------------------\n");
       
    return 0;

}