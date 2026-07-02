#include "mpi.h"
#include <stdio.h>

int main(int argc,char *argv[]){
        int rank,size,source_id,dest_id;
        int tag = 42;
        int recvd_tag, recvd_from,recvd_count;
        int msg[2];
        int mensaje = 1;
        int zeroflag = 0;
        msg[0] = mensaje;
        MPI_Init(&argc,&argv);
        MPI_Comm_rank(MPI_COMM_WORLD,&rank);
        MPI_Comm_size(MPI_COMM_WORLD,&size);
        MPI_Status status;
        recvd_tag = status.MPI_TAG;
        recvd_from = status.MPI_SOURCE;
        if(rank == 0){
                printf("P%d: envia %d -> P%d\n",rank, msg[0],rank+1);
                dest_id = rank+1;
                msg[1] = rank;
                MPI_Send(msg,2,MPI_INT,dest_id,tag,MPI_COMM_WORLD);
        }
        while (msg[0]!=0){
                MPI_Recv(msg,2,MPI_INT, MPI_ANY_SOURCE,tag,MPI_COMM_WORLD, &status);

                if(msg[0] == 0 && zeroflag != 0 && rank == size-1){
                        printf("P%d Termina\n",rank);
                }

                if(zeroflag == 1 && msg[0] == 0 && rank == size-1){
                        break;
                }

                 if(rank == size-1){
                        msg[0] = msg[0]-1;
                        dest_id = 0;
                }else{
                        dest_id = rank+1;
                }

                printf("P%d: envia %d -> P%d\n",rank, msg[0],dest_id);
                msg[1] = rank;
                MPI_Send(msg,2,MPI_INT,dest_id,tag,MPI_COMM_WORLD);

                if(msg[0] == 0 && rank == size-1 && zeroflag == 0){
                        msg[0] = msg[0]+1;
                        zeroflag = 1;
                }
                if(rank != size-1 && msg[0]==0){
                        printf("P%d Termina\n",rank);
                }
        }
        MPI_Finalize();
        if(rank == 0) printf("READY\n");
        return 0;
}
