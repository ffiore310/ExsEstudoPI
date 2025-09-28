#!/bin/bash
#SBATCH --job-name=mpi_hello
#SBATCH --output=saidaex3Manual.txt
#SBATCH --partition=normal
#SBATCH --mem=1GB
#SBATCH --nodes=2
#SBATCH --ntasks=5
#SBATCH --cpus-per-task=1
#SBATCH --time=00:02:00
#SBATCH --export=ALL


# Faça load nos módulos dentro do nó de computação
source /etc/profile
. /opt/spack/share/spack/setup-env.sh
module use /opt/spack/share/spack/lmod/linux-rocky9-x86_64/Core
module --ignore_cache load "openmpi/5.0.8-gcc-14.2.0"

# Execute o seu binário com o MPI
mpirun -np $SLURM_NTASKS ./ex3