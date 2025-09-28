#!/bin/bash
#SBATCH --job-name=omp_scheduler_test   # nome do job
#SBATCH --output=output_omp_schedulers.out  # arquivo de saída
#SBATCH --ntasks=1                      # 1 processo (1 task MPI)
#SBATCH --partition=normal
#SBATCH --cpus-per-task=4               # 4 CPUs para essa task → 4 threads OMP
#SBATCH --time=00:05:00                 # tempo máximo de execução
#SBATCH --mem=2G                        # Memória total do job (ex.: 2 GB)

# garante que o OpenMP use exatamente os recursos alocados pelo SLURM
export OMP_NUM_THREADS=${SLURM_CPUS_PER_TASK}

# executa o binário
./omp_ex_omp 10000000