#include "mpi.h"
#include <stdio.h>

int main(int argc,char *argv[]){
        int rank,size,source_id,dest_id;
        int tag = 42;
        int recvd_tag, recvd_from,recvd_count;
        int msg[2];
        MPI_Init(&argc,&argv);
        MPI_Comm_rank(MPI_COMM_WORLD,&rank);
        MPI_Comm_size(MPI_COMM_WORLD,&size);
        MPI_Status status;
        recvd_tag = status.MPI_TAG;
        recvd_from = status.MPI_SOURCE;
        if (rank!=0){
                MPI_Recv(msg,2,MPI_INT, MPI_ANY_SOURCE,tag,MPI_COMM_WORLD, &status);
                printf("soy Nodo %d recibiendo Mensaje %d del proceso %d\n",rank,msg[0],msg[1]);

                if(rank<size-1){
                        printf("soy proseso %d enviando %d al proceso %d\n",rank, msg[0],rank+1);
                        msg[1] = rank;
                        dest_id = rank+1;
                        MPI_Send(msg,2,MPI_INT,dest_id,tag,MPI_COMM_WORLD);
                }
        }else{
                int mensaje = 4;
                printf("soy proseso %d enviando %d al proceso %d\n",rank, mensaje,rank+1);
                msg[0] = mensaje;
                msg[1] = rank;
                dest_id = rank+1;
                MPI_Send(msg,2,MPI_INT,dest_id,tag,MPI_COMM_WORLD);
        }
        MPI_Finalize();
        if(rank == 0) printf("READY\n");
        return 0;
}
