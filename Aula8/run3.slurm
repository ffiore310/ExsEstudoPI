#!/bin/bash
#SBATCH --job-name=mpi_openmp
#SBATCH --output=saida3.txt
#SBATCH --nodes=4                 # 4 nós (computadores)
#SBATCH --ntasks-per-node=1       # 1 rank por nó
#SBATCH --cpus-per-task=4         # 4 threads OMP por rank
#SBATCH --time=00:10:00
#SBATCH --partition=normal
#SBATCH --mem=1G                  # 1 GiB por nó

export OMP_NUM_THREADS=${SLURM_CPUS_PER_TASK}
export OMP_PROC_BIND=close
export OMP_PLACES=cores

# Execute o seu binário com o MPI
mpirun -np $SLURM_NTASKS ./ex3