 #include "mpi.h"
#include <stdio.h>
#include <math.h>

/*Compilar con -lm*/

int main(int argc,char *argv[]){
        int rank,size,dest_id;
        int tag = 42;
        int recvd_tag, recvd_from,recvd_count;
        int msg[2];
        int mensaje = 1;
        msg[0] = mensaje;
        MPI_Init(&argc,&argv);
        MPI_Comm_rank(MPI_COMM_WORLD,&rank);
        MPI_Comm_size(MPI_COMM_WORLD,&size);
        MPI_Status status;
        recvd_tag = status.MPI_TAG;
        recvd_from = status.MPI_SOURCE;
        if(rank == 0){
                int next = 1;
                int counter = 1;
                while(rank+next < size){
                        dest_id = rank + next;
                        msg[1] = rank;
                        MPI_Send(msg,2,MPI_INT,dest_id,tag,MPI_COMM_WORLD);
                        printf("Soy %d y envio un %d al nodo %d de %d procesos\n",rank,msg[0],dest_id,size-1);
                        next = pow(2,counter);
                        counter = counter + 1;
                }
        }else{
                MPI_Recv(msg,2,MPI_INT, MPI_ANY_SOURCE,tag,MPI_COMM_WORLD, &status);
                printf("Soy nodo %d y recibi un %d del nodo %d de %d procesos\n",rank,msg[0],msg[1],size-1);
                int next = pow(2,floor(log2(rank))+1);
                int counter = floor(log2(rank)+2);
                while(rank +next < size){
                        dest_id = rank+next;
                        msg[1] = rank;
                        MPI_Send(msg,2,MPI_INT,dest_id,tag,MPI_COMM_WORLD);
                        printf("Soy %d y envio un %d al nodo %d de %d procesos\n",rank,msg[0],dest_id,size-1);
                        next = pow(2,counter);
                        counter = counter + 1;
                }
        }
        MPI_Finalize();
        if(rank == 0) printf("READY\n");
        return 0;
}
