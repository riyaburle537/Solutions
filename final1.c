Q31
A communication network consists of 10 routers interconnected through multiple 
links. Each link has a different transmission cost, and the objective is to identify a low
cost path between a source and destination. 
Implement a Genetic Algorithm to optimize network routing. 
Requirements: 
• Represent a candidate route as a chromosome. 
• Define fitness using total routing cost. 
• Ensure that routes contain valid connected links. 
• Apply selection, crossover and mutation. 
• Identify the route with minimum cost. 
Expected output: Optimized network path and total routing cost.
// QUESTION 31
#include <stdio.h>
#include <stdlib.h>

#define N 10
#define POP 30
#define GEN 100

int graph[N][N];
int pop[POP][N], next[POP][N];
int best[N], bestCost = 99999;

void connect(int a, int b, int cost) {
    graph[a][b] = graph[b][a] = cost;
}

// Decode chromosome into a valid route
int route(int a[], int show) {
    int visited[N] = {0};
    int u = 0, cost = 0;

    visited[0] = 1;

    if (show)
        printf("R0");

    while (u != N-1) {
        int v = -1, priority = 99999;

        for (int i = 0; i < N; i++) {
            if (graph[u][i] && !visited[i] &&
                a[i] < priority) {

                priority = a[i];
                v = i;
            }
        }

        if (v == -1)
            return 99999;

        cost += graph[u][v];
        visited[v] = 1;
        u = v;

        if (show)
            printf(" -> R%d", u);
    }

    return cost;
}

void copy(int a[], int b[]) {
    for (int i = 0; i < N; i++)
        a[i] = b[i];
}

int selectParent() {
    int a = rand()%POP;
    int b = rand()%POP;

    return route(pop[a],0) < route(pop[b],0) ? a : b;
}

int main() {
    srand(42);

    for (int i = 0; i < N-1; i++)
        connect(i, i+1, 2+i%4);

    connect(0,3,4);
    connect(1,5,6);
    connect(3,6,3);
    connect(6,9,4);
    connect(2,7,8);
    connect(5,9,7);

    for (int p = 0; p < POP; p++)
        for (int i = 0; i < N; i++)
            pop[p][i] = rand()%100;

    for (int gen = 0; gen <= GEN; gen++) {

        for (int p = 0; p < POP; p++) {
            int cost = route(pop[p],0);

            if (cost < bestCost) {
                bestCost = cost;
                copy(best,pop[p]);
            }
        }

        if (gen == GEN)
            break;

        copy(next[0],best);

        for (int p = 1; p < POP; p++) {
            int a = selectParent();
            int b = selectParent();
            int cut = rand()%N;

            for (int i = 0; i < N; i++)
                next[p][i] = i < cut ?
                             pop[a][i] : pop[b][i];

            if (rand()%100 < 40)
                next[p][rand()%N] = rand()%100;
        }

        for (int p = 0; p < POP; p++)
            copy(pop[p],next[p]);
    }

    if (bestCost == 99999) {
        printf("No valid route found.");
        return 0;
    }

    printf("Optimized Network Route:\n");
    route(best,1);

    printf("\nRouting Cost: %d\n",bestCost);

    return 0;
}


Q32
A machine learning dataset contains 20 input features. Some features are irrelevant or 
redundant, and using all features may increase computational complexity. 
Develop a Genetic Algorithm to identify an optimal subset of features that maximizes 
classification accuracy while minimizing the number of selected features. 
Requirements: 
• Represent each chromosome using a binary string of length 20. 
• 1 indicates selected feature and 0 indicates excluded feature. 
• Define fitness using classification accuracy and feature count. 
• Apply selection, crossover and mutation. 
• Compare model performance using all features and selected features. 
Expected output: Optimal feature subset and classification performance.
// QUESTION 32
#include <stdio.h>
#include <stdlib.h>

#define N 20
#define POP 30
#define GEN 100
#define SAMPLES 100
#define TRAIN 60

double data[SAMPLES][N];
int label[SAMPLES];

double mean[2][N];

int pop[POP][N], next[POP][N], best[N];

double bestCost = 99999;

int countFeatures(int a[]) {
    int count = 0;

    for (int i = 0; i < N; i++)
        count += a[i];

    return count;
}

double accuracy(int a[]) {
    int correct = 0;

    for (int s = TRAIN; s < SAMPLES; s++) {

        double d0 = 0, d1 = 0;

        for (int i = 0; i < N; i++) {
            if (a[i]) {
                double x = data[s][i]-mean[0][i];
                double y = data[s][i]-mean[1][i];

                d0 += x*x;
                d1 += y*y;
            }
        }

        int predicted = d1 < d0 ? 1 : 0;

        if (predicted == label[s])
            correct++;
    }

    return 100.0*correct/(SAMPLES-TRAIN);
}

double fitness(int a[]) {
    if (countFeatures(a) == 0)
        return 99999;

    return 100-accuracy(a)+0.5*countFeatures(a);
}

void copy(int a[], int b[]) {
    for (int i = 0; i < N; i++)
        a[i] = b[i];
}

int selectParent() {
    int a = rand()%POP;
    int b = rand()%POP;

    return fitness(pop[a]) < fitness(pop[b]) ? a : b;
}

int main() {
    srand(42);

    int count[2] = {0};

    // Generate sample classification dataset
    for (int s = 0; s < SAMPLES; s++) {
        label[s] = s%2;

        for (int i = 0; i < N; i++) {
            data[s][i] = rand()%100/100.0;

            // First four features are informative
            if (i < 4)
                data[s][i] += label[s]*0.8;

            if (s < TRAIN)
                mean[label[s]][i] += data[s][i];
        }

        if (s < TRAIN)
            count[label[s]]++;
    }

    for (int c = 0; c < 2; c++)
        for (int i = 0; i < N; i++)
            mean[c][i] /= count[c];

    for (int p = 0; p < POP; p++)
        for (int i = 0; i < N; i++)
            pop[p][i] = rand()%2;

    for (int gen = 0; gen <= GEN; gen++) {

        for (int p = 0; p < POP; p++) {
            double cost = fitness(pop[p]);

            if (cost < bestCost) {
                bestCost = cost;
                copy(best,pop[p]);
            }
        }

        if (gen == GEN)
            break;

        copy(next[0],best);

        for (int p = 1; p < POP; p++) {
            int a = selectParent();
            int b = selectParent();
            int cut = rand()%N;

            for (int i = 0; i < N; i++)
                next[p][i] = i < cut ?
                             pop[a][i] : pop[b][i];

            if (rand()%100 < 40) {
                int i = rand()%N;
                next[p][i] = 1-next[p][i];
            }
        }

        for (int p = 0; p < POP; p++)
            copy(pop[p],next[p]);
    }

    int all[N];

    for (int i = 0; i < N; i++)
        all[i] = 1;

    printf("All Features Accuracy: %.2f%%\n",
           accuracy(all));

    printf("\nSelected Features: ");

    for (int i = 0; i < N; i++)
        if (best[i])
            printf("F%d ",i+1);

    printf("\nFeature Count: %d\n",
           countFeatures(best));

    printf("Selected Features Accuracy: %.2f%%\n",
           accuracy(best));

    return 0;
}

Q33
A researcher wants to optimize the hyperparameters of a neural network to improve 
classification performance.The parameters include learning rate, number of hidden layers, number of neurons and 
batch size. 
Develop a Genetic Algorithm to identify an effective hyperparameter combination. 
Requirements: 
• Represent hyperparameters as chromosomes. 
• Define fitness using validation accuracy or another suitable validation metric. 
• Apply selection, crossover and mutation. 
• Evaluate different generations. 
• Identify the best hyperparameter combination. 
Expected output: Optimized hyperparameters and corresponding model 
performance.
// QUESTION 33
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 4
#define POP 20
#define GEN 30
#define MAX 16
#define EPOCHS 100

int pop[POP][N], next[POP][N], best[N];

double lr[] = {0.01, 0.05, 0.1, 0.2};
int layers[] = {1, 2, 3};
int neurons[] = {4, 8, 16};
int batch[] = {1, 4, 8, 16};

int domain[N] = {4, 3, 3, 4};

double bestScore = -99999;

double data[100][2];
int label[100];

double sigmoid(double x) {
    return 1.0 / (1.0 + exp(-x));
}

// Train neural network and calculate validation accuracy
double fitness(int a[]) {

    double rate = lr[a[0]];
    int L = layers[a[1]];
    int H = neurons[a[2]];
    int B = batch[a[3]];

    double w[4][MAX][MAX+1] = {0};
    double out[5][MAX] = {0};
    double delta[4][MAX] = {0};

    int size[5];

    size[0] = 2;

    for (int l = 1; l <= L; l++)
        size[l] = H;

    size[L+1] = 1;

    // Initialize weights
    for (int l = 0; l <= L; l++)
        for (int j = 0; j < size[l+1]; j++)
            for (int i = 0; i <= size[l]; i++)
                w[l][j][i] =
                    sin(1+l*100+j*20+i)*0.5;

    // Training
    for (int epoch = 0; epoch < EPOCHS; epoch++) {

        for (int start = 0; start < 80; start += B) {

            double grad[4][MAX][MAX+1] = {0};

            int end = start+B;

            if (end > 80)
                end = 80;

            for (int s = start; s < end; s++) {

                out[0][0] = data[s][0];
                out[0][1] = data[s][1];

                // Forward propagation
                for (int l = 0; l <= L; l++) {

                    for (int j = 0; j < size[l+1]; j++) {

                        double sum = w[l][j][size[l]];

                        for (int i = 0; i < size[l]; i++)
                            sum += w[l][j][i]*out[l][i];

                        out[l+1][j] = sigmoid(sum);
                    }
                }

                // Output error
                delta[L][0] =
                    label[s]-out[L+1][0];

                // Backpropagation
                for (int l = L-1; l >= 0; l--) {

                    for (int j = 0; j < size[l+1]; j++) {

                        double error = 0;

                        for (int k = 0; k < size[l+2]; k++)
                            error += delta[l+1][k]
                                     *w[l+1][k][j];

                        double v = out[l+1][j];

                        delta[l][j] = error*v*(1-v);
                    }
                }

                // Accumulate gradients
                for (int l = 0; l <= L; l++) {

                    for (int j = 0; j < size[l+1]; j++) {

                        for (int i = 0; i < size[l]; i++)
                            grad[l][j][i] +=
                                delta[l][j]*out[l][i];

                        grad[l][j][size[l]] += delta[l][j];
                    }
                }
            }

            // Update weights using batch gradient
            for (int l = 0; l <= L; l++)
                for (int j = 0; j < size[l+1]; j++)
                    for (int i = 0; i <= size[l]; i++)
                        w[l][j][i] +=
                            rate*grad[l][j][i]/(end-start);
        }
    }

    // Validation accuracy
    int correct = 0;

    for (int s = 80; s < 100; s++) {

        out[0][0] = data[s][0];
        out[0][1] = data[s][1];

        for (int l = 0; l <= L; l++) {

            for (int j = 0; j < size[l+1]; j++) {

                double sum = w[l][j][size[l]];

                for (int i = 0; i < size[l]; i++)
                    sum += w[l][j][i]*out[l][i];

                out[l+1][j] = sigmoid(sum);
            }
        }

        int predicted = out[L+1][0] >= 0.5;

        if (predicted == label[s])
            correct++;
    }

    return 100.0*correct/20;
}

void copy(int a[], int b[]) {
    for (int i = 0; i < N; i++)
        a[i] = b[i];
}

double scores[POP];

int selectParent() {
    int a = rand()%POP;
    int b = rand()%POP;

    return scores[a] > scores[b] ? a : b;
}

int main() {

    srand(42);

    // Generate sample classification dataset
    for (int s = 0; s < 100; s++) {

        data[s][0] = rand()%100/100.0;
        data[s][1] = rand()%100/100.0;

        label[s] = data[s][0]+data[s][1] > 1;
    }

    // Initialize population
    for (int p = 0; p < POP; p++)
        for (int i = 0; i < N; i++)
            pop[p][i] = rand()%domain[i];

    // Genetic Algorithm
    for (int gen = 0; gen <= GEN; gen++) {

        for (int p = 0; p < POP; p++) {

            scores[p] = fitness(pop[p]);

            if (scores[p] > bestScore) {

                bestScore = scores[p];
                copy(best, pop[p]);
            }
        }

        if (gen%5 == 0)
            printf("Generation %d: %.2f%%\n",
                   gen, bestScore);

        if (gen == GEN)
            break;

        // Elitism
        copy(next[0], best);

        for (int p = 1; p < POP; p++) {

            int a = selectParent();
            int b = selectParent();
            int cut = rand()%N;

            // Crossover
            for (int i = 0; i < N; i++)
                next[p][i] = i < cut ?
                             pop[a][i] : pop[b][i];

            // Mutation
            if (rand()%100 < 40) {

                int i = rand()%N;

                next[p][i] = rand()%domain[i];
            }
        }

        for (int p = 0; p < POP; p++)
            copy(pop[p], next[p]);
    }

    printf("\nOptimized Hyperparameters:\n");

    printf("Learning Rate: %.3f\n", lr[best[0]]);
    printf("Hidden Layers: %d\n", layers[best[1]]);
    printf("Neurons: %d\n", neurons[best[2]]);
    printf("Batch Size: %d\n", batch[best[3]]);

    printf("Validation Accuracy: %.2f%%\n",
           bestScore);

    return 0;
}
Q34
A wireless sensor network must cover a geographical area using a limited number of 
sensor nodes. Each sensor has a specified communication and sensing range. 
Develop a Genetic Algorithm to identify suitable sensor positions that maximize 
coverage while minimizing the number of sensors. 
Requirements: 
• Represent sensor positions as chromosomes. 
• Define fitness using coverage percentage and number of sensors. 
• Avoid unnecessary overlap between sensor coverage regions. 
• Apply selection, crossover and mutation. 
• Display the optimized sensor positions. 
Expected output: Optimized sensor placement and coverage percentage. 
// QUESTION 34
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define POP 40
#define GEN 200
#define SIZE 10

// Each gene represents a sensor position.
// -1 means the sensor is inactive.

int pop[POP][N], next[POP][N], best[N];

double bestScore = -99999;

int coverage(int a[], int *overlap) {
    int covered = 0;
    *overlap = 0;

    for (int x = 0; x < SIZE; x++) {
        for (int y = 0; y < SIZE; y++) {

            int count = 0;

            for (int s = 0; s < N; s++) {
                if (a[s] == -1)
                    continue;

                int dx = x-a[s]/SIZE;
                int dy = y-a[s]%SIZE;

                if (dx*dx+dy*dy <= 9)
                    count++;
            }

            if (count > 0)
                covered++;

            if (count > 1)
                *overlap += count-1;
        }
    }

    return covered;
}

double fitness(int a[]) {
    int overlap, active = 0;
    int covered = coverage(a,&overlap);

    for (int i = 0; i < N; i++)
        if (a[i] != -1)
            active++;

    return covered-3*active-0.2*overlap;
}

void copy(int a[], int b[]) {
    for (int i = 0; i < N; i++)
        a[i] = b[i];
}

int selectParent() {
    int a = rand()%POP;
    int b = rand()%POP;

    return fitness(pop[a]) > fitness(pop[b]) ? a : b;
}

int main() {
    srand(42);

    for (int p = 0; p < POP; p++)
        for (int i = 0; i < N; i++)
            pop[p][i] = rand()%101-1;

    for (int gen = 0; gen <= GEN; gen++) {

        for (int p = 0; p < POP; p++) {
            double score = fitness(pop[p]);

            if (score > bestScore) {
                bestScore = score;
                copy(best,pop[p]);
            }
        }

        if (gen == GEN)
            break;

        copy(next[0],best);

        for (int p = 1; p < POP; p++) {
            int a = selectParent();
            int b = selectParent();
            int cut = rand()%N;

            for (int i = 0; i < N; i++)
                next[p][i] = i < cut ?
                             pop[a][i] : pop[b][i];

            if (rand()%100 < 50)
                next[p][rand()%N] = rand()%101-1;
        }

        for (int p = 0; p < POP; p++)
            copy(pop[p],next[p]);
    }

    int active = 0, overlap;

    printf("Optimized Sensor Positions:\n");

    for (int i = 0; i < N; i++) {
        if (best[i] != -1) {
            printf("Sensor %d: (%d,%d)\n",
                   ++active,best[i]/SIZE,best[i]%SIZE);
        }
    }

    printf("\nActive Sensors: %d\n",active);

    printf("Coverage: %d%%\n",
           coverage(best,&overlap));

    printf("Overlap Count: %d\n",overlap);

    return 0;
}


Q35
A smart city has four interconnected traffic signals. Each signal controls traffic moving 
in different directions. Traffic density varies throughout the day, resulting in different 
vehicle waiting times. 
Develop a PSO-based optimization system to determine the optimal green signal 
duration for each traffic signal to minimize the average waiting time of vehicles. 
Requirements: 
• Represent each particle as a set of green signal durations. 
• Initialize particle positions and velocities randomly. 
• Define a fitness function based on average vehicle waiting time. 
• Implement personal best (pBest) and global best (gBest). 
• Update particle velocity and position using PSO equations. 
• Apply minimum and maximum signal duration constraints. 
• Plot the fitness improvement over iterations. 
Expected output: Optimized traffic signal timings and minimum average waiting time.
// QUESTION 35
#include <stdio.h>
#include <stdlib.h>

#define N 4
#define P 30
#define ITER 100

double pos[P][N], vel[P][N];
double pbest[P][N], gbest[N];

double pscore[P], gscore = 1e9;

int traffic[N] = {100,60,80,40};

double random01() {
    return (double)rand()/RAND_MAX;
}

double waiting(double a[]) {
    double wait = 0, total = 0;

    for (int i = 0; i < N; i++) {
        double red = 120-a[i];

        wait += traffic[i]*red*red/240.0;
        total += traffic[i];
    }

    return wait/total;
}

double fitness(double a[]) {
    double sum = 0;

    for (int i = 0; i < N; i++)
        sum += a[i];

    double cost = waiting(a);

    if (sum > 120)
        cost += 100*(sum-120);

    return cost;
}

int main() {
    srand(42);

    double initial[N] = {30,30,30,30};

    for (int p = 0; p < P; p++) {
        pscore[p] = 1e9;

        for (int i = 0; i < N; i++) {
            pos[p][i] = 10+50*random01();
            vel[p][i] = random01()*2-1;
        }
    }

    for (int i = 0; i < N; i++)
        pos[0][i] = initial[i];

    for (int t = 0; t <= ITER; t++) {

        for (int p = 0; p < P; p++) {
            double cost = fitness(pos[p]);

            if (cost < pscore[p]) {
                pscore[p] = cost;

                for (int i = 0; i < N; i++)
                    pbest[p][i] = pos[p][i];
            }

            if (cost < gscore) {
                gscore = cost;

                for (int i = 0; i < N; i++)
                    gbest[i] = pos[p][i];
            }
        }

        if (t%10 == 0) {
            printf("Iteration %3d: %.2f ",
                   t,gscore);

            for (int k = 0; k < (int)gscore/2; k++)
                printf("*");

            printf("\n");
        }

        if (t == ITER)
            break;

        for (int p = 0; p < P; p++) {
            for (int i = 0; i < N; i++) {

                vel[p][i] = 0.7*vel[p][i]
                    +1.5*random01()*
                    (pbest[p][i]-pos[p][i])
                    +1.5*random01()*
                    (gbest[i]-pos[p][i]);

                pos[p][i] += vel[p][i];

                if (pos[p][i] < 10)
                    pos[p][i] = 10;

                if (pos[p][i] > 60)
                    pos[p][i] = 60;
            }
        }
    }

    printf("\nOptimized Signal Timings:\n");

    for (int i = 0; i < N; i++)
        printf("Signal %d: %.2f seconds\n",
               i+1,gbest[i]);

    printf("\nInitial Wait: %.2f seconds\n",
           waiting(initial));

    printf("Optimized Wait: %.2f seconds\n",
           waiting(gbest));

    return 0;
}


Q36
A logistics company operates 10 electric vehicles to deliver packages to 30 customers. 
Each vehicle has a limited battery capacity, and different routes consume different 
amounts of energy. 
Develop a PSO-based optimization system to minimize the total energy consumption of 
the delivery fleet. 
Requirements: 
• Represent each particle as a candidate delivery solution. 
• Define a fitness function based on total energy consumption. 
• Consider vehicle battery capacity and delivery constraints. 
• Implement pBest and gBest updates. 
• Identify the optimal delivery solution. 
• Compare energy consumption before and after optimization. 
Expected output: Energy-efficient delivery solution and total energy consumption. 
// QUESTION 36
#include <stdio.h>
#include <stdlib.h>

#define N 30
#define V 10
#define P 40
#define ITER 300

double pos[P][N], vel[P][N];
double pbest[P][N], gbest[N];

double pscore[P], gscore = 1e9;

int demand[N], energy[N];
int capacity[V], battery[V], rate[V];

double random01() {
    return (double)rand()/RAND_MAX;
}

int vehicle(double x) {
    return (int)(x+0.5);
}

double fitness(double a[]) {
    int load[V] = {0}, e[V] = {0};
    double cost = 0;

    for (int i = 0; i < N; i++) {
        int v = vehicle(a[i]);

        load[v] += demand[i];
        e[v] += energy[i]*rate[v];
    }

    for (int v = 0; v < V; v++) {
        cost += e[v];

        if (load[v] > capacity[v])
            cost += 1000*(load[v]-capacity[v]);

        if (e[v] > battery[v])
            cost += 1000*(e[v]-battery[v]);
    }

    return cost;
}

void display(double a[]) {
    int total = 0, valid = 1;

    for (int v = 0; v < V; v++) {
        int load = 0, e = 0;

        printf("\nVehicle %d: ",v+1);

        for (int i = 0; i < N; i++) {
            if (vehicle(a[i]) == v) {
                printf("C%d ",i+1);

                load += demand[i];
                e += energy[i]*rate[v];
            }
        }

        printf("\nLoad: %d/%d",load,capacity[v]);
        printf(" Energy: %d/%d\n",e,battery[v]);

        total += e;

        if (load > capacity[v] || e > battery[v])
            valid = 0;
    }

    printf("Total Energy: %d\n",total);

    printf("Constraints: %s\n",
           valid ? "Satisfied" : "Violated");
}

int main() {
    srand(42);

    double initial[N];

    for (int i = 0; i < N; i++) {
        demand[i] = 1+i%4;
        energy[i] = 2+i%5;
        initial[i] = i%V;
    }

    for (int v = 0; v < V; v++) {
        capacity[v] = 12;
        battery[v] = 50;
        rate[v] = 1+v%3;
    }

    for (int p = 0; p < P; p++) {
        pscore[p] = 1e9;

        for (int i = 0; i < N; i++) {
            pos[p][i] = random01()*(V-1);
            vel[p][i] = random01()*2-1;
        }
    }

    for (int i = 0; i < N; i++)
        pos[0][i] = initial[i];

    for (int t = 0; t <= ITER; t++) {

        for (int p = 0; p < P; p++) {
            double cost = fitness(pos[p]);

            if (cost < pscore[p]) {
                pscore[p] = cost;

                for (int i = 0; i < N; i++)
                    pbest[p][i] = pos[p][i];
            }

            if (cost < gscore) {
                gscore = cost;

                for (int i = 0; i < N; i++)
                    gbest[i] = pos[p][i];
            }
        }

        if (t == ITER)
            break;

        for (int p = 0; p < P; p++) {
            for (int i = 0; i < N; i++) {

                vel[p][i] = 0.7*vel[p][i]
                    +1.5*random01()*
                    (pbest[p][i]-pos[p][i])
                    +1.5*random01()*
                    (gbest[i]-pos[p][i]);

                pos[p][i] += vel[p][i];

                if (pos[p][i] < 0)
                    pos[p][i] = 0;

                if (pos[p][i] > V-1)
                    pos[p][i] = V-1;
            }
        }
    }

    printf("Before Optimization:\n");
    display(initial);

    printf("\nAfter Optimization:\n");
    display(gbest);

    return 0;
}


Q37
A cloud service provider has 10 virtual machines and 20 incoming computational tasks. 
Each task has different CPU and memory requirements. 
Develop a PSO-based resource allocation system to distribute tasks among virtual 
machines while minimizing load imbalance and resource wastage. 
Requirements: 
• Represent each particle as a task-to-VM allocation. 
• Define fitness using CPU utilization, memory utilization and load imbalance. 
• Consider VM capacity constraints. 
• Implement velocity and position updates. 
• Identify the best task allocation. 
• Compare resource utilization before and after optimization. 
Expected output: Optimized VM allocation and balanced resource utilization. 
// QUESTION 37
#include <stdio.h>
#include <stdlib.h>

#define N 20
#define V 10
#define P 40
#define ITER 200

double pos[P][N], vel[P][N];
double pbest[P][N], gbest[N];

double pscore[P], gscore = 1e9;

int cpu[N], memory[N];

double random01() {
    return (double)rand()/RAND_MAX;
}

double fitness(double a[]) {
    int c[V] = {0}, m[V] = {0};
    int totalC = 0, totalM = 0;
    double cost = 0;

    for (int i = 0; i < N; i++) {
        int v = (int)(a[i]+0.5);

        c[v] += cpu[i];
        m[v] += memory[i];

        totalC += cpu[i];
        totalM += memory[i];
    }

    for (int v = 0; v < V; v++) {

        cost += abs(c[v]-totalC/V);
        cost += abs(m[v]-totalM/V);

        if (c[v] > 100)
            cost += 100*(c[v]-100);

        if (m[v] > 100)
            cost += 100*(m[v]-100);
    }

    return cost;
}

void display(double a[]) {
    int c[V] = {0}, m[V] = {0};

    for (int i = 0; i < N; i++) {
        int v = (int)(a[i]+0.5);

        c[v] += cpu[i];
        m[v] += memory[i];
    }

    printf("VM\tCPU\tMemory\n");

    for (int v = 0; v < V; v++)
        printf("%d\t%d%%\t%d%%\n",
               v+1,c[v],m[v]);

    printf("Imbalance Cost: %.2f\n",fitness(a));
}

int main() {
    srand(42);

    double initial[N];

    for (int i = 0; i < N; i++) {
        cpu[i] = 10+rand()%31;
        memory[i] = 10+rand()%31;
        initial[i] = i%V;
    }

    for (int p = 0; p < P; p++) {
        pscore[p] = 1e9;

        for (int i = 0; i < N; i++) {
            pos[p][i] = random01()*(V-1);
            vel[p][i] = random01()*2-1;
        }
    }

    for (int i = 0; i < N; i++)
        pos[0][i] = initial[i];

    for (int t = 0; t <= ITER; t++) {

        for (int p = 0; p < P; p++) {
            double cost = fitness(pos[p]);

            if (cost < pscore[p]) {
                pscore[p] = cost;

                for (int i = 0; i < N; i++)
                    pbest[p][i] = pos[p][i];
            }

            if (cost < gscore) {
                gscore = cost;

                for (int i = 0; i < N; i++)
                    gbest[i] = pos[p][i];
            }
        }

        if (t == ITER)
            break;

        for (int p = 0; p < P; p++) {
            for (int i = 0; i < N; i++) {

                vel[p][i] = 0.7*vel[p][i]
                    +1.5*random01()*
                    (pbest[p][i]-pos[p][i])
                    +1.5*random01()*
                    (gbest[i]-pos[p][i]);

                pos[p][i] += vel[p][i];

                if (pos[p][i] < 0)
                    pos[p][i] = 0;

                if (pos[p][i] > V-1)
                    pos[p][i] = V-1;
            }
        }
    }

    printf("Before Optimization:\n");
    display(initial);

    printf("\nAfter Optimization:\n");
    display(gbest);

    printf("\nOptimized Task Allocation:\n");

    for (int i = 0; i < N; i++)
        printf("Task %d -> VM %d\n",
               i+1,(int)(gbest[i]+0.5)+1);

    return 0;
}


Q38
A wireless sensor network must monitor a geographical area using a limited number of 
sensors. Each sensor has a fixed sensing radius, and the objective is to maximize the 
geographical area covered by the sensors. 
Develop a PSO-based sensor placement system. 
Requirements: 
• Represent each particle as the coordinates of sensor nodes. 
• Initialize particle positions randomly. 
• Define fitness using percentage of area covered. 
• Implement pBest and gBest. 
• Apply boundary constraints to sensor positions. 
• Display the optimized sensor positions and coverage area. 
Expected output: Optimal sensor locations and maximum coverage percentage. 
// QUESTION 38
#include <stdio.h>
#include <stdlib.h>

#define S 5
#define N 10
#define P 30
#define ITER 150

double pos[P][N], vel[P][N];
double pbest[P][N], gbest[N];

double pscore[P], gscore = 1e9;

double random01() {
    return (double)rand()/RAND_MAX;
}

double coverage(double a[]) {
    int covered = 0;

    for (int x = 0; x < 10; x++) {
        for (int y = 0; y < 10; y++) {

            for (int s = 0; s < S; s++) {

                double dx = x-a[2*s];
                double dy = y-a[2*s+1];

                if (dx*dx+dy*dy <= 9) {
                    covered++;
                    break;
                }
            }
        }
    }

    return covered;
}

double fitness(double a[]) {
    return 100-coverage(a);
}

int main() {
    srand(42);

    for (int p = 0; p < P; p++) {
        pscore[p] = 1e9;

        for (int i = 0; i < N; i++) {
            pos[p][i] = 9*random01();
            vel[p][i] = random01()*2-1;
        }
    }

    for (int t = 0; t <= ITER; t++) {

        for (int p = 0; p < P; p++) {
            double cost = fitness(pos[p]);

            if (cost < pscore[p]) {
                pscore[p] = cost;

                for (int i = 0; i < N; i++)
                    pbest[p][i] = pos[p][i];
            }

            if (cost < gscore) {
                gscore = cost;

                for (int i = 0; i < N; i++)
                    gbest[i] = pos[p][i];
            }
        }

        if (t == ITER)
            break;

        for (int p = 0; p < P; p++) {
            for (int i = 0; i < N; i++) {

                vel[p][i] = 0.7*vel[p][i]
                    +1.5*random01()*
                    (pbest[p][i]-pos[p][i])
                    +1.5*random01()*
                    (gbest[i]-pos[p][i]);

                pos[p][i] += vel[p][i];

                if (pos[p][i] < 0)
                    pos[p][i] = 0;

                if (pos[p][i] > 9)
                    pos[p][i] = 9;
            }
        }
    }

    printf("Optimized Sensor Positions:\n");

    for (int s = 0; s < S; s++)
        printf("Sensor %d: (%.2f,%.2f)\n",
               s+1,gbest[2*s],gbest[2*s+1]);

    printf("\nCoverage: %.2f%%\n",
           coverage(gbest));

    return 0;
}


Q39
A power generation company operates five generators with different generation 
capacities and operating costs. 
The company must generate a specified amount of electricity while minimizing the total 
generation cost. 
Develop a PSO-based economic load dispatch optimization system. 
Requirements: 
• Represent each particle as the power output of five generators. 
• Define fitness using the total generation cost. 
• Consider minimum and maximum generator capacities. 
• Ensure total generation meets the required electricity demand. 
• Implement PSO velocity and position updates. 
• Display the optimal power distribution and generation cost. 
Expected output: Minimum-cost power generation schedule. 
// QUESTION 39
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define P 40
#define ITER 200
#define DEMAND 300

double minimum[N] = {10,20,15,10,20};
double maximum[N] = {100,80,90,70,100};

double rate[N] = {5,7,4,8,6};

double pos[P][N], vel[P][N];
double pbest[P][N], gbest[N];

double pscore[P], gscore = 1e9;

double random01() {
    return (double)rand()/RAND_MAX;
}

double fitness(double a[]) {
    double cost = 0;

    for (int i = 0; i < N; i++)
        cost += rate[i]*a[i];

    return cost;
}

void repair(double a[]) {
    double total = 0;

    for (int i = 0; i < N; i++) {

        if (a[i] < minimum[i])
            a[i] = minimum[i];

        if (a[i] > maximum[i])
            a[i] = maximum[i];

        total += a[i];
    }

    double diff = DEMAND-total;

    for (int i = 0; i < N; i++) {

        if (diff > 0) {
            double space = maximum[i]-a[i];
            double change = diff < space ?
                            diff : space;

            a[i] += change;
            diff -= change;
        }

        else if (diff < 0) {
            double space = a[i]-minimum[i];
            double change = -diff < space ?
                            -diff : space;

            a[i] -= change;
            diff += change;
        }
    }
}

int main() {
    srand(42);

    for (int p = 0; p < P; p++) {
        pscore[p] = 1e9;

        for (int i = 0; i < N; i++) {
            pos[p][i] = minimum[i]+random01()*
                        (maximum[i]-minimum[i]);

            vel[p][i] = random01()*2-1;
        }

        repair(pos[p]);
    }

    for (int t = 0; t <= ITER; t++) {

        for (int p = 0; p < P; p++) {
            double cost = fitness(pos[p]);

            if (cost < pscore[p]) {
                pscore[p] = cost;

                for (int i = 0; i < N; i++)
                    pbest[p][i] = pos[p][i];
            }

            if (cost < gscore) {
                gscore = cost;

                for (int i = 0; i < N; i++)
                    gbest[i] = pos[p][i];
            }
        }

        if (t == ITER)
            break;

        for (int p = 0; p < P; p++) {

            for (int i = 0; i < N; i++) {

                vel[p][i] = 0.7*vel[p][i]
                    +1.5*random01()*
                    (pbest[p][i]-pos[p][i])
                    +1.5*random01()*
                    (gbest[i]-pos[p][i]);

                pos[p][i] += vel[p][i];
            }

            repair(pos[p]);
        }
    }

    double total = 0;

    printf("Optimized Power Distribution:\n");

    for (int i = 0; i < N; i++) {
        printf("Generator %d: %.2f MW\n",
               i+1,gbest[i]);

        total += gbest[i];
    }

    printf("\nRequired Demand: %d MW\n",DEMAND);
    printf("Total Generation: %.2f MW\n",total);
    printf("Generation Cost: %.2f\n",gscore);

    return 0;
}

Q40
A manufacturing company produces multiple products using different machines. Each 
machine has a limited operating capacity, and each product requires a specific 
amount of processing time. 
Develop a PSO-based optimization system to minimize the total production cost and 
processing time. 
Requirements: 
• Represent each particle as a production allocation. 
• Define a fitness function based on production cost and completion time. 
• Consider machine capacity constraints.
• Update particle positions and velocities. 
• Identify the best production allocation. 
Expected output: Optimized production plan. 
// QUESTION 40
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define M 3
#define P 30
#define ITER 150

int time[N][M] = {
    {4,6,5},
    {7,3,5},
    {5,4,6},
    {3,7,4},
    {6,5,3}
};

int cost[N][M] = {
    {20,25,22},
    {30,18,24},
    {25,20,28},
    {15,30,20},
    {28,24,16}
};

int capacity[M] = {10,10,10};

double pos[P][N], vel[P][N];
double pbest[P][N], gbest[N];

double pscore[P], gscore = 1e9;

double random01() {
    return (double)rand()/RAND_MAX;
}

double fitness(double a[]) {
    int load[M] = {0};
    int totalCost = 0, makespan = 0;
    int penalty = 0;

    for (int i = 0; i < N; i++) {
        int m = (int)(a[i]+0.5);

        load[m] += time[i][m];
        totalCost += cost[i][m];
    }

    for (int m = 0; m < M; m++) {

        if (load[m] > makespan)
            makespan = load[m];

        if (load[m] > capacity[m])
            penalty += 1000*(load[m]-capacity[m]);
    }

    return totalCost+5*makespan+penalty;
}

int main() {
    srand(42);

    for (int p = 0; p < P; p++) {
        pscore[p] = 1e9;

        for (int i = 0; i < N; i++) {
            pos[p][i] = random01()*(M-1);
            vel[p][i] = random01()*2-1;
        }
    }

    for (int t = 0; t <= ITER; t++) {

        for (int p = 0; p < P; p++) {
            double value = fitness(pos[p]);

            if (value < pscore[p]) {
                pscore[p] = value;

                for (int i = 0; i < N; i++)
                    pbest[p][i] = pos[p][i];
            }

            if (value < gscore) {
                gscore = value;

                for (int i = 0; i < N; i++)
                    gbest[i] = pos[p][i];
            }
        }

        if (t == ITER)
            break;

        for (int p = 0; p < P; p++) {
            for (int i = 0; i < N; i++) {

                vel[p][i] = 0.7*vel[p][i]
                    +1.5*random01()*
                    (pbest[p][i]-pos[p][i])
                    +1.5*random01()*
                    (gbest[i]-pos[p][i]);

                pos[p][i] += vel[p][i];

                if (pos[p][i] < 0)
                    pos[p][i] = 0;

                if (pos[p][i] > M-1)
                    pos[p][i] = M-1;
            }
        }
    }

    int load[M] = {0};
    int totalCost = 0, makespan = 0;
    int valid = 1;

    printf("Optimized Production Plan:\n");

    for (int i = 0; i < N; i++) {
        int m = (int)(gbest[i]+0.5);

        printf("Product %d -> Machine %d\n",i+1,m+1);

        load[m] += time[i][m];
        totalCost += cost[i][m];
    }

    printf("\nMachine Utilization:\n");

    for (int m = 0; m < M; m++) {
        printf("Machine %d: %d/%d hours\n",
               m+1,load[m],capacity[m]);

        if (load[m] > makespan)
            makespan = load[m];

        if (load[m] > capacity[m])
            valid = 0;
    }

    printf("\nTotal Production Cost: %d\n",totalCost);
    printf("Completion Time: %d hours\n",makespan);

    printf("Constraints: %s\n",
           valid ? "Satisfied" : "Violated");

    return 0;
}


Q41
A municipality supplies water to five residential areas through a network of pipelines 
and pumps. Each area has a different water demand, and pumping water incurs energy 
costs. 
Develop a PSO-based optimization system to minimize pumping energy while satisfying 
the water demand of all residential areas. 
Requirements: 
• Represent particles as water flow allocations. 
• Define fitness using total pumping energy. 
• Consider pipeline capacity constraints. 
• Ensure minimum water demand is satisfied. 
• Display the optimized water distribution. 
Expected output: Energy-efficient water distribution plan.
// QUESTION 41
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define P 30
#define ITER 150

double demand[N] = {30,40,25,50,35};
double capacity[N] = {60,70,50,80,60};
double rate[N] = {2,3,1.5,2.5,2};

double pos[P][N], vel[P][N];
double pbest[P][N], gbest[N];
double pscore[P], gscore = 1e9;

double random01() {
    return (double)rand()/RAND_MAX;
}

double fitness(double a[]) {
    double energy = 0;

    for (int i = 0; i < N; i++)
        energy += rate[i]*a[i]*a[i]/100;

    return energy;
}

int main() {
    srand(42);

    double initial[N];

    for (int i = 0; i < N; i++)
        initial[i] = capacity[i];

    for (int p = 0; p < P; p++) {
        pscore[p] = 1e9;

        for (int i = 0; i < N; i++) {
            pos[p][i] = demand[i]+random01()*
                        (capacity[i]-demand[i]);

            vel[p][i] = random01()*2-1;
        }
    }

    for (int t = 0; t <= ITER; t++) {

        for (int p = 0; p < P; p++) {
            double cost = fitness(pos[p]);

            if (cost < pscore[p]) {
                pscore[p] = cost;

                for (int i = 0; i < N; i++)
                    pbest[p][i] = pos[p][i];
            }

            if (cost < gscore) {
                gscore = cost;

                for (int i = 0; i < N; i++)
                    gbest[i] = pos[p][i];
            }
        }

        if (t == ITER)
            break;

        for (int p = 0; p < P; p++) {
            for (int i = 0; i < N; i++) {

                vel[p][i] = 0.7*vel[p][i]
                    +1.5*random01()*
                    (pbest[p][i]-pos[p][i])
                    +1.5*random01()*
                    (gbest[i]-pos[p][i]);

                pos[p][i] += vel[p][i];

                if (pos[p][i] < demand[i])
                    pos[p][i] = demand[i];

                if (pos[p][i] > capacity[i])
                    pos[p][i] = capacity[i];
            }
        }
    }

    printf("Optimized Water Distribution:\n");
    printf("Area\tDemand\tCapacity\tFlow\n");

    for (int i = 0; i < N; i++)
        printf("%d\t%.0f\t%.0f\t\t%.2f\n",
               i+1,demand[i],capacity[i],gbest[i]);

    printf("\nInitial Energy: %.2f\n",
           fitness(initial));

    printf("Optimized Energy: %.2f\n",gscore);

    printf("All water demands satisfied.\n");

    return 0;
}


Q42
A solar power plant wants to maximize electricity generation by selecting suitable tilt 
angles for its solar panels. 
Develop a PSO-based optimization system to determine the optimal tilt angle under 
specified sunlight conditions. 
Requirements: 
• Represent each particle as a candidate tilt angle. 
• Define fitness using estimated solar energy generation. 
• Set minimum and maximum tilt angle constraints. 
• Implement PSO. 
• Compare energy generation at the initial and optimized angles. 
Expected output: Optimal solar panel tilt angle and maximum estimated energy 
generation.
// QUESTION 42
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define P 30
#define ITER 100
#define PI 3.141592653589793

double pos[P], vel[P];
double pbest[P], pscore[P];

double gbest, gscore = -1;

double random01() {
    return (double)rand()/RAND_MAX;
}

double energy(double angle) {
    double sunlight = 1000;
    double idealTilt = 35;

    return sunlight*cos((angle-idealTilt)*PI/180);
}

int main() {
    srand(42);

    double initial = 10;

    for (int p = 0; p < P; p++) {
        pos[p] = random01()*90;
        vel[p] = random01()*2-1;
        pscore[p] = -1;
    }

    pos[0] = initial;

    for (int t = 0; t <= ITER; t++) {

        for (int p = 0; p < P; p++) {

            double score = energy(pos[p]);

            if (score > pscore[p]) {
                pscore[p] = score;
                pbest[p] = pos[p];
            }

            if (score > gscore) {
                gscore = score;
                gbest = pos[p];
            }
        }

        if (t == ITER)
            break;

        for (int p = 0; p < P; p++) {

            vel[p] = 0.7*vel[p]
                +1.5*random01()*(pbest[p]-pos[p])
                +1.5*random01()*(gbest-pos[p]);

            pos[p] += vel[p];

            if (pos[p] < 0)
                pos[p] = 0;

            if (pos[p] > 90)
                pos[p] = 90;
        }
    }

    printf("Solar Panel Optimization\n");

    printf("\nInitial Tilt: %.2f degrees\n",initial);
    printf("Initial Energy: %.2f units\n",
           energy(initial));

    printf("\nOptimal Tilt: %.2f degrees\n",gbest);
    printf("Maximum Estimated Energy: %.2f units\n",
           gscore);

    printf("Improvement: %.2f%%\n",
           100*(gscore-energy(initial))/energy(initial));

    return 0;
}

Q43
A researcher wants to improve the classification accuracy of a neural network by 
optimizing its hyperparameters. 
The parameters include learning rate, number of hidden neurons, batch size and 
number of hidden layers. 
Develop a PSO-based hyperparameter optimization system. 
Requirements: 
• Represent each particle as a hyperparameter combination. 
• Define fitness using validation accuracy or validation loss. 
• Initialize particle positions and velocities. 
• Update pBest and gBest. 
• Evaluate different hyperparameter combinations. 
• Compare the model performance before and after optimization. 
Expected output: Optimized hyperparameter combination and corresponding 
classification performance.
// QUESTION 43
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 4
#define P 15
#define ITER 30
#define SAMPLES 100
#define TRAIN 80
#define MAX_H 16
#define MAX_L 3
#define EPOCHS 100

double lr[] = {0.01, 0.05, 0.1, 0.2};
int neurons[] = {4, 8, 16};
int batch[] = {4, 8, 16};
int layers[] = {1, 2, 3};

int maximum[N] = {3, 2, 2, 2};

double data[SAMPLES][2];
int label[SAMPLES];

double pos[P][N], vel[P][N];
double pbest[P][N], gbest[N];

double pscore[P], gscore = -1e9;

double cache[4][3][3][3];
int evaluated[4][3][3][3];

double random01() {
    return (double)rand() / RAND_MAX;
}

double sigmoid(double x) {
    return 1.0 / (1.0 + exp(-x));
}

// Generate classification dataset
void generateData() {
    for (int i = 0; i < SAMPLES; i++) {
        data[i][0] = random01();
        data[i][1] = random01();

        label[i] =
            data[i][0] + data[i][1] > 1.0;
    }
}

// Train neural network and return validation accuracy
double trainNetwork(double rate, int H,
                    int B, int L) {

    double w[MAX_L+1][MAX_H][MAX_H] = {0};
    double bias[MAX_L+1][MAX_H] = {0};

    double a[MAX_L+2][MAX_H];
    double delta[MAX_L+1][MAX_H];

    double dw[MAX_L+1][MAX_H][MAX_H];
    double db[MAX_L+1][MAX_H];

    int size[MAX_L+2];

    size[0] = 2;

    for (int l = 1; l <= L; l++)
        size[l] = H;

    size[L+1] = 1;

    // Deterministic weight initialization
    unsigned int seed = 123;

    for (int l = 0; l <= L; l++) {
        for (int j = 0; j < size[l+1]; j++) {
            for (int k = 0; k < size[l]; k++) {

                seed = seed*1664525u+1013904223u;

                w[l][j][k] =
                    (seed%1000)/1000.0-0.5;
            }
        }
    }

    // Training
    for (int epoch = 0; epoch < EPOCHS; epoch++) {

        for (int start = 0; start < TRAIN;
             start += B) {

            int end = start+B;

            if (end > TRAIN)
                end = TRAIN;

            // Reset gradients
            for (int l = 0; l <= L; l++) {
                for (int j = 0;
                     j < size[l+1]; j++) {

                    db[l][j] = 0;

                    for (int k = 0;
                         k < size[l]; k++)
                        dw[l][j][k] = 0;
                }
            }

            for (int s = start; s < end; s++) {

                a[0][0] = data[s][0];
                a[0][1] = data[s][1];

                // Forward propagation
                for (int l = 0; l <= L; l++) {
                    for (int j = 0;
                         j < size[l+1]; j++) {

                        double z = bias[l][j];

                        for (int k = 0;
                             k < size[l]; k++)
                            z += w[l][j][k]*a[l][k];

                        a[l+1][j] = sigmoid(z);
                    }
                }

                // Output layer error
                delta[L][0] =
                    a[L+1][0]-label[s];

                // Backpropagation
                for (int l = L-1; l >= 0; l--) {
                    for (int j = 0;
                         j < size[l+1]; j++) {

                        double error = 0;

                        for (int k = 0;
                             k < size[l+2]; k++)

                            error += w[l+1][k][j]*
                                     delta[l+1][k];

                        double v = a[l+1][j];

                        delta[l][j] =
                            error*v*(1-v);
                    }
                }

                // Accumulate gradients
                for (int l = 0; l <= L; l++) {
                    for (int j = 0;
                         j < size[l+1]; j++) {

                        db[l][j] += delta[l][j];

                        for (int k = 0;
                             k < size[l]; k++)

                            dw[l][j][k] +=
                                delta[l][j]*a[l][k];
                    }
                }
            }

            // Mini-batch weight update
            for (int l = 0; l <= L; l++) {
                for (int j = 0;
                     j < size[l+1]; j++) {

                    bias[l][j] -=
                        rate*db[l][j]/(end-start);

                    for (int k = 0;
                         k < size[l]; k++)

                        w[l][j][k] -=
                            rate*dw[l][j][k]/
                            (end-start);
                }
            }
        }
    }

    // Validation
    int correct = 0;

    for (int s = TRAIN; s < SAMPLES; s++) {

        a[0][0] = data[s][0];
        a[0][1] = data[s][1];

        for (int l = 0; l <= L; l++) {
            for (int j = 0; j < size[l+1]; j++) {

                double z = bias[l][j];

                for (int k = 0; k < size[l]; k++)
                    z += w[l][j][k]*a[l][k];

                a[l+1][j] = sigmoid(z);
            }
        }

        int prediction = a[L+1][0] >= 0.5;

        if (prediction == label[s])
            correct++;
    }

    return 100.0*correct/(SAMPLES-TRAIN);
}

// Fitness based on actual validation accuracy
double fitness(double a[]) {

    int l = (int)(a[0]+0.5);
    int n = (int)(a[1]+0.5);
    int b = (int)(a[2]+0.5);
    int h = (int)(a[3]+0.5);

    // Avoid retraining previously evaluated models
    if (!evaluated[l][n][b][h]) {

        cache[l][n][b][h] =
            trainNetwork(lr[l], neurons[n],
                         batch[b], layers[h]);

        evaluated[l][n][b][h] = 1;
    }

    return cache[l][n][b][h];
}

void display(double a[]) {

    printf("Learning Rate: %.3f\n",
           lr[(int)(a[0]+0.5)]);

    printf("Hidden Neurons: %d\n",
           neurons[(int)(a[1]+0.5)]);

    printf("Batch Size: %d\n",
           batch[(int)(a[2]+0.5)]);

    printf("Hidden Layers: %d\n",
           layers[(int)(a[3]+0.5)]);

    printf("Validation Accuracy: %.2f%%\n",
           fitness(a));
}

int main() {

    srand(42);

    generateData();

    double initial[N] = {0,0,2,2};

    // Initialize particles
    for (int p = 0; p < P; p++) {

        pscore[p] = -1e9;

        for (int i = 0; i < N; i++) {

            pos[p][i] =
                random01()*maximum[i];

            vel[p][i] =
                random01()*2-1;
        }
    }

    for (int i = 0; i < N; i++)
        pos[0][i] = initial[i];

    // PSO optimization
    for (int t = 0; t <= ITER; t++) {

        for (int p = 0; p < P; p++) {

            double score = fitness(pos[p]);

            // Update personal best
            if (score > pscore[p]) {

                pscore[p] = score;

                for (int i = 0; i < N; i++)
                    pbest[p][i] = pos[p][i];
            }

            // Update global best
            if (score > gscore) {

                gscore = score;

                for (int i = 0; i < N; i++)
                    gbest[i] = pos[p][i];
            }
        }

        if (t%5 == 0)
            printf("Iteration %d: %.2f%%\n",
                   t,gscore);

        if (t == ITER)
            break;

        // Update velocity and position
        for (int p = 0; p < P; p++) {
            for (int i = 0; i < N; i++) {

                vel[p][i] =
                    0.7*vel[p][i]
                    +1.5*random01()*
                    (pbest[p][i]-pos[p][i])
                    +1.5*random01()*
                    (gbest[i]-pos[p][i]);

                pos[p][i] += vel[p][i];

                if (pos[p][i] < 0)
                    pos[p][i] = 0;

                if (pos[p][i] > maximum[i])
                    pos[p][i] = maximum[i];
            }
        }
    }

    printf("\nBefore Optimization:\n");
    display(initial);

    printf("\nAfter Optimization:\n");
    display(gbest);

    printf("\nAccuracy Improvement: %.2f "
           "percentage points\n",
           gscore-fitness(initial));

    return 0;
}

Q44
A machine learning dataset contains 20 features. Some features are irrelevant or 
redundant, which can reduce model efficiency. 
Develop a PSO-based feature selection system to identify the most useful subset of 
features. 
Requirements: 
• Represent each particle using a binary vector of length 20. 
• 1 indicates selected feature and 0 indicates excluded feature. 
• Define fitness using classification accuracy and number of selected features. 
• Implement Binary PSO. 
• Compare classification performance using all features and selected features. 
Expected output: Optimal feature subset and classification accuracy.
// QUESTION 44
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 20
#define P 30
#define ITER 100
#define SAMPLES 100
#define TRAIN 60

double data[SAMPLES][N];
double mean[2][N];

int label[SAMPLES];

int pos[P][N], pbest[P][N], gbest[N];

double vel[P][N];
double pscore[P], gscore = 1e9;

double random01() {
    return (double)rand()/RAND_MAX;
}

int countFeatures(int a[]) {
    int count = 0;

    for (int i = 0; i < N; i++)
        count += a[i];

    return count;
}

double accuracy(int a[]) {
    int correct = 0;

    for (int s = TRAIN; s < SAMPLES; s++) {

        double d0 = 0, d1 = 0;

        for (int i = 0; i < N; i++) {
            if (a[i]) {

                double x = data[s][i]-mean[0][i];
                double y = data[s][i]-mean[1][i];

                d0 += x*x;
                d1 += y*y;
            }
        }

        int prediction = d1 < d0 ? 1 : 0;

        if (prediction == label[s])
            correct++;
    }

    return 100.0*correct/(SAMPLES-TRAIN);
}

double fitness(int a[]) {
    if (countFeatures(a) == 0)
        return 99999;

    return 100-accuracy(a)+0.5*countFeatures(a);
}

int main() {
    srand(42);

    int count[2] = {0};

    for (int s = 0; s < SAMPLES; s++) {
        label[s] = s%2;

        for (int i = 0; i < N; i++) {
            data[s][i] = random01();

            if (i < 4)
                data[s][i] += label[s]*0.8;

            if (s < TRAIN)
                mean[label[s]][i] += data[s][i];
        }

        if (s < TRAIN)
            count[label[s]]++;
    }

    for (int c = 0; c < 2; c++)
        for (int i = 0; i < N; i++)
            mean[c][i] /= count[c];

    for (int p = 0; p < P; p++) {
        pscore[p] = 1e9;

        for (int i = 0; i < N; i++) {
            pos[p][i] = rand()%2;
            vel[p][i] = random01()*2-1;
        }
    }

    for (int t = 0; t <= ITER; t++) {

        for (int p = 0; p < P; p++) {

            double cost = fitness(pos[p]);

            if (cost < pscore[p]) {
                pscore[p] = cost;

                for (int i = 0; i < N; i++)
                    pbest[p][i] = pos[p][i];
            }

            if (cost < gscore) {
                gscore = cost;

                for (int i = 0; i < N; i++)
                    gbest[i] = pos[p][i];
            }
        }

        if (t == ITER)
            break;

        for (int p = 0; p < P; p++) {
            for (int i = 0; i < N; i++) {

                vel[p][i] = 0.7*vel[p][i]
                    +1.5*random01()*
                    (pbest[p][i]-pos[p][i])
                    +1.5*random01()*
                    (gbest[i]-pos[p][i]);

                double sigmoid =
                    1.0/(1.0+exp(-vel[p][i]));

                pos[p][i] = random01() < sigmoid;
            }
        }
    }

    int all[N];

    for (int i = 0; i < N; i++)
        all[i] = 1;

    printf("Before Feature Selection:\n");
    printf("Features: %d\n",N);
    printf("Accuracy: %.2f%%\n",accuracy(all));

    printf("\nAfter Feature Selection:\n");

    printf("Selected Features: ");

    for (int i = 0; i < N; i++)
        if (gbest[i])
            printf("F%d ",i+1);

    printf("\nFeature Count: %d\n",
           countFeatures(gbest));

    printf("Accuracy: %.2f%%\n",accuracy(gbest));

    return 0;
}


Q45
A computer network consists of 10 routers interconnected through communication 
links. Each link has a different transmission cost and delay. 
Develop a PSO-based optimization system to find an efficient path between a source 
router and destination router. 
Requirements: 
• Represent particles as candidate network paths. 
• Define fitness using transmission cost and delay. 
• Ensure that selected paths contain valid network links. 
• Implement pBest and gBest. 
• Identify the best routing path. 
Expected output: Optimized network path with minimum routing cost
// QUESTION 45
#include <stdio.h>
#include <stdlib.h>

#define N 10
#define P 40
#define ITER 150

int graph[N][N], delay[N][N];

double pos[P][N], vel[P][N];
double pbest[P][N], gbest[N];

double pscore[P], gscore = 1e9;

double random01() {
    return (double)rand()/RAND_MAX;
}

void connect(int a,int b,int c,int d) {
    graph[a][b] = graph[b][a] = c;
    delay[a][b] = delay[b][a] = d;
}

double route(double a[],int show) {
    int visited[N] = {0};
    int u = 0, cost = 0, time = 0;

    visited[0] = 1;

    if (show)
        printf("R0");

    while (u != N-1) {

        int v = -1;
        double priority = 1e9;

        for (int i = 0; i < N; i++) {

            if (graph[u][i] && !visited[i] &&
                a[i] < priority) {

                priority = a[i];
                v = i;
            }
        }

        if (v == -1)
            return 99999;

        cost += graph[u][v];
        time += delay[u][v];

        visited[v] = 1;
        u = v;

        if (show)
            printf(" -> R%d",u);
    }

    if (show) {
        printf("\nTransmission Cost: %d\n",cost);
        printf("Total Delay: %d ms\n",time);
    }

    return cost+time;
}

int main() {
    srand(42);

    for (int i = 0; i < N-1; i++)
        connect(i,i+1,2+i%4,1+i%3);

    connect(0,3,4,2);
    connect(1,5,6,3);
    connect(3,6,3,1);
    connect(6,9,4,2);
    connect(2,7,8,4);
    connect(5,9,7,3);

    for (int p = 0; p < P; p++) {
        pscore[p] = 1e9;

        for (int i = 0; i < N; i++) {
            pos[p][i] = random01();
            vel[p][i] = random01()*2-1;
        }
    }

    for (int t = 0; t <= ITER; t++) {

        for (int p = 0; p < P; p++) {

            double cost = route(pos[p],0);

            if (cost < pscore[p]) {
                pscore[p] = cost;

                for (int i = 0; i < N; i++)
                    pbest[p][i] = pos[p][i];
            }

            if (cost < gscore) {
                gscore = cost;

                for (int i = 0; i < N; i++)
                    gbest[i] = pos[p][i];
            }
        }

        if (t == ITER)
            break;

        for (int p = 0; p < P; p++) {
            for (int i = 0; i < N; i++) {

                vel[p][i] = 0.7*vel[p][i]
                    +1.5*random01()*
                    (pbest[p][i]-pos[p][i])
                    +1.5*random01()*
                    (gbest[i]-pos[p][i]);

                pos[p][i] += vel[p][i];

                if (pos[p][i] < 0)
                    pos[p][i] = 0;

                if (pos[p][i] > 1)
                    pos[p][i] = 1;
            }
        }
    }

    if (gscore >= 99999) {
        printf("No valid path found.");
        return 0;
    }

    printf("Optimized Network Path:\n");

    route(gbest,1);

    printf("Combined Routing Cost: %.2f\n",gscore);

    return 0;
}

Q46
A medical imaging application needs to segment an image into different regions based 
on pixel intensity. 
Develop a PSO-based image segmentation system to identify optimal intensity 
thresholds. 
Requirements: 
• Represent each particle as a set of image segmentation thresholds. 
• Define fitness using Otsu's between-class variance or another suitable 
segmentation objective. 
• Implement particle position and velocity updates. 
• Identify optimal thresholds. 
• Compare the original image and segmented image. 
Expected output: Segmented image and optimal threshold values.

// QUESTION 46
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define P 30
#define ITER 100

int image[N][N] = {
    {10,20,30,100,110},
    {15,25,40,120,130},
    {20,35,45,140,150},
    {180,190,200,210,220},
    {185,195,205,230,240}
};

double pos[P][2], vel[P][2];
double pbest[P][2], gbest[2];

double pscore[P], gscore = -1;

double random01() {
    return (double)rand()/RAND_MAX;
}

void thresholds(double a[],int *t1,int *t2) {
    *t1 = (int)a[0];
    *t2 = (int)a[1];

    if (*t1 > *t2) {
        int temp = *t1;
        *t1 = *t2;
        *t2 = temp;
    }
}

double fitness(double a[]) {
    int t1,t2;
    thresholds(a,&t1,&t2);

    double sum[3] = {0};
    int count[3] = {0};

    double total = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {

            int pixel = image[i][j];

            int c = pixel <= t1 ? 0 :
                    pixel <= t2 ? 1 : 2;

            count[c]++;
            sum[c] += pixel;
            total += pixel;
        }
    }

    double mean = total/(N*N);
    double variance = 0;

    for (int c = 0; c < 3; c++) {

        if (count[c] == 0)
            return -1;

        double mc = sum[c]/count[c];
        double weight = (double)count[c]/(N*N);

        variance += weight*(mc-mean)*(mc-mean);
    }

    return variance;
}

int main() {
    srand(42);

    for (int p = 0; p < P; p++) {
        pscore[p] = -2;

        for (int i = 0; i < 2; i++) {
            pos[p][i] = random01()*254;
            vel[p][i] = random01()*2-1;
        }
    }

    pos[0][0] = 70;
    pos[0][1] = 165;

    for (int t = 0; t <= ITER; t++) {

        for (int p = 0; p < P; p++) {

            double score = fitness(pos[p]);

            if (score > pscore[p]) {
                pscore[p] = score;

                for (int i = 0; i < 2; i++)
                    pbest[p][i] = pos[p][i];
            }

            if (score > gscore) {
                gscore = score;

                for (int i = 0; i < 2; i++)
                    gbest[i] = pos[p][i];
            }
        }

        if (t == ITER)
            break;

        for (int p = 0; p < P; p++) {
            for (int i = 0; i < 2; i++) {

                vel[p][i] = 0.7*vel[p][i]
                    +1.5*random01()*
                    (pbest[p][i]-pos[p][i])
                    +1.5*random01()*
                    (gbest[i]-pos[p][i]);

                pos[p][i] += vel[p][i];

                if (pos[p][i] < 0)
                    pos[p][i] = 0;

                if (pos[p][i] > 254)
                    pos[p][i] = 254;
            }
        }
    }

    int t1,t2;
    thresholds(gbest,&t1,&t2);

    printf("Optimal Thresholds: %d and %d\n",t1,t2);

    printf("\nOriginal Image:\n");

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf("%4d",image[i][j]);

        printf("\n");
    }

    printf("\nSegmented Image:\n");

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {

            int pixel = image[i][j];

            int value = pixel <= t1 ? 0 :
                        pixel <= t2 ? 128 : 255;

            printf("%4d",value);
        }

        printf("\n");
    }

    printf("\nOtsu Fitness: %.2f\n",gscore);

    return 0;
}


Q47
A logistics company has a central warehouse and 10 customer locations where 
packages must be delivered. A delivery vehicle must visit every customer exactly once 
and return to the warehouse. Each route between two locations has a different 
distance. 
Develop an ACO-based optimization system to identify the shortest delivery route. 
Requirements: 
• Represent the warehouse and customer locations as graph nodes. 
• Define distances between locations using a distance matrix. 
• Initialize pheromone values on all possible routes. 
• Calculate transition probabilities using pheromone intensity and heuristic 
information. 
• Implement ant tour construction. 
• Apply pheromone evaporation and pheromone deposition. 
• Identify the shortest delivery route. 
• Plot the improvement in route distance over iterations. 
Expected output: Optimal delivery route and minimum total distance. 
// QUESTION 47
#include <stdio.h>
#include <stdlib.h>

#define N 11
#define ANTS 30
#define ITER 100

int x[N] = {0,2,5,7,3,8,9,4,6,1,10};
int y[N] = {0,3,1,5,8,2,7,4,9,6,3};

int distance[N][N];
double pheromone[N][N];

int best[N+1], bestCost = 99999;

double random01() {
    return (double)rand()/RAND_MAX;
}

int choose(int u,int visited[]) {
    double weight[N] = {0};
    double total = 0;
    int last = -1;

    for (int v = 0; v < N; v++) {

        if (!visited[v]) {

            double d = distance[u][v];

            weight[v] = pheromone[u][v]/(d*d);

            total += weight[v];
            last = v;
        }
    }

    double r = random01()*total;

    for (int v = 0; v < N; v++) {

        if (weight[v] > 0) {
            r -= weight[v];

            if (r <= 0)
                return v;
        }
    }

    return last;
}

int main() {
    srand(42);

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {

            distance[i][j] =
                abs(x[i]-x[j])+abs(y[i]-y[j]);

            pheromone[i][j] = 1.0;
        }
    }

    for (int t = 0; t < ITER; t++) {

        // Pheromone evaporation
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                pheromone[i][j] *= 0.8;

        for (int a = 0; a < ANTS; a++) {

            int visited[N] = {0};
            int path[N+1];
            int cost = 0;

            path[0] = 0;
            visited[0] = 1;

            // Construct ant tour
            for (int i = 1; i < N; i++) {

                int u = path[i-1];
                int v = choose(u,visited);

                path[i] = v;
                visited[v] = 1;

                cost += distance[u][v];
            }

            path[N] = 0;
            cost += distance[path[N-1]][0];

            if (cost < bestCost) {

                bestCost = cost;

                for (int i = 0; i <= N; i++)
                    best[i] = path[i];
            }

            // Pheromone deposition
            double deposit = 100.0/cost;

            for (int i = 0; i < N; i++) {

                int u = path[i];
                int v = path[i+1];

                pheromone[u][v] += deposit;
                pheromone[v][u] += deposit;
            }
        }

        if ((t+1)%10 == 0 || t == 0) {

            printf("Iteration %3d: %3d ",
                   t+1,bestCost);

            for (int i = 0; i < bestCost/2; i++)
                printf("*");

            printf("\n");
        }
    }

    printf("\nBest Delivery Route:\n");
    printf("Warehouse -> ");

    for (int i = 1; i < N; i++)
        printf("C%d -> ",best[i]);

    printf("Warehouse\n");

    printf("Minimum Distance Found: %d\n",bestCost);

    return 0;
}


Q48
An ambulance service needs to transport patients from a hospital to different 
emergency locations in a city. The road network consists of several intersections, and 
each road has a different travelling time.
Develop an ACO-based route optimization system to identify the shortest-time path 
from the hospital to an emergency location. 
Requirements: 
• Represent intersections as graph nodes. 
• Assign travelling times to road connections. 
• Initialize pheromone values. 
• Calculate the probability of selecting the next intersection. 
• Implement pheromone updating. 
• Identify the minimum-time route. 
Expected output: Optimized ambulance route and estimated travelling time.
// QUESTION 48
#include <stdio.h>
#include <stdlib.h>

#define N 6
#define ANTS 30
#define ITER 100

char *name[N] = {
    "Hospital","A","B","C","D","Emergency"
};

int graph[N][N] = {
    {0,4,2,0,0,0},
    {4,0,1,5,0,0},
    {2,1,0,8,3,0},
    {0,5,8,0,2,4},
    {0,0,3,2,0,3},
    {0,0,0,4,3,0}
};

double pheromone[N][N];

int best[N], bestLength;
int bestCost = 99999;

double random01() {
    return (double)rand()/RAND_MAX;
}

int choose(int u,int visited[]) {
    double weight[N] = {0};
    double total = 0;
    int last = -1;

    for (int v = 0; v < N; v++) {

        if (graph[u][v] && !visited[v]) {

            double d = graph[u][v];

            weight[v] = pheromone[u][v]/(d*d);

            total += weight[v];
            last = v;
        }
    }

    if (last == -1)
        return -1;

    double r = random01()*total;

    for (int v = 0; v < N; v++) {

        if (weight[v] > 0) {

            r -= weight[v];

            if (r <= 0)
                return v;
        }
    }

    return last;
}

int main() {
    srand(42);

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            pheromone[i][j] = graph[i][j] ? 1.0 : 0;

    for (int t = 0; t < ITER; t++) {

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                pheromone[i][j] *= 0.8;

        for (int a = 0; a < ANTS; a++) {

            int visited[N] = {0};
            int path[N];

            int u = 0, cost = 0, length = 1;

            path[0] = 0;
            visited[0] = 1;

            while (u != N-1) {

                int v = choose(u,visited);

                if (v == -1)
                    break;

                cost += graph[u][v];

                path[length++] = v;
                visited[v] = 1;

                u = v;
            }

            // Update only successful paths
            if (u == N-1) {

                if (cost < bestCost) {

                    bestCost = cost;
                    bestLength = length;

                    for (int i = 0; i < length; i++)
                        best[i] = path[i];
                }

                double deposit = 100.0/cost;

                for (int i = 0; i < length-1; i++) {

                    int x = path[i];
                    int y = path[i+1];

                    pheromone[x][y] += deposit;
                    pheromone[y][x] += deposit;
                }
            }
        }
    }

    if (bestCost == 99999) {
        printf("No route found.");
        return 0;
    }

    printf("Optimized Ambulance Route:\n");

    for (int i = 0; i < bestLength; i++) {

        printf("%s",name[best[i]]);

        if (i < bestLength-1)
            printf(" -> ");
    }

    printf("\nMinimum Travel Time Found: %d minutes\n",
           bestCost);

    return 0;
}

Q49
A communication network consists of 10 routers connected through multiple 
communication links. Each link has a different transmission cost and delay. 
Develop an ACO-based network routing system to identify an efficient path between a 
source router and a destination router. 
Requirements: 
• Represent routers as graph nodes. 
• Define link costs and connectivity. 
• Initialize pheromone levels on network links. 
• Define heuristic information based on link cost. 
• Implement ant-based route selection. 
• Update pheromone levels based on successful paths. 
• Identify the path with minimum routing cost. 
Expected output: Optimized network path and total routing cost. 
// QUESTION 49
#include <stdio.h>
#include <stdlib.h>

#define N 10
#define ANTS 30
#define ITER 100

int graph[N][N], delay[N][N];

double pheromone[N][N];

int best[N], bestLength;
int bestCost = 99999;

double random01() {
    return (double)rand()/RAND_MAX;
}

void connect(int a,int b,int c,int d) {
    graph[a][b] = graph[b][a] = c;
    delay[a][b] = delay[b][a] = d;
}

int choose(int u,int visited[]) {
    double weight[N] = {0};
    double total = 0;
    int last = -1;

    for (int v = 0; v < N; v++) {

        if (graph[u][v] && !visited[v]) {

            double cost = graph[u][v]+delay[u][v];

            weight[v] = pheromone[u][v]/(cost*cost);

            total += weight[v];
            last = v;
        }
    }

    if (last == -1)
        return -1;

    double r = random01()*total;

    for (int v = 0; v < N; v++) {

        if (weight[v] > 0) {

            r -= weight[v];

            if (r <= 0)
                return v;
        }
    }

    return last;
}

int main() {
    srand(42);

    for (int i = 0; i < N-1; i++)
        connect(i,i+1,2+i%4,1+i%3);

    connect(0,3,4,2);
    connect(1,5,6,3);
    connect(3,6,3,1);
    connect(6,9,4,2);
    connect(2,7,8,4);
    connect(5,9,7,3);

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            pheromone[i][j] = graph[i][j] ? 1.0 : 0;

    for (int t = 0; t < ITER; t++) {

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                pheromone[i][j] *= 0.8;

        for (int a = 0; a < ANTS; a++) {

            int visited[N] = {0};
            int path[N];

            int u = 0, cost = 0, length = 1;

            path[0] = 0;
            visited[0] = 1;

            while (u != N-1) {

                int v = choose(u,visited);

                if (v == -1)
                    break;

                cost += graph[u][v]+delay[u][v];

                path[length++] = v;
                visited[v] = 1;

                u = v;
            }

            if (u == N-1) {

                if (cost < bestCost) {

                    bestCost = cost;
                    bestLength = length;

                    for (int i = 0; i < length; i++)
                        best[i] = path[i];
                }

                double deposit = 100.0/cost;

                for (int i = 0; i < length-1; i++) {

                    int x = path[i];
                    int y = path[i+1];

                    pheromone[x][y] += deposit;
                    pheromone[y][x] += deposit;
                }
            }
        }
    }

    if (bestCost == 99999) {
        printf("No valid route found.");
        return 0;
    }

    printf("Optimized Network Path:\n");

    int totalCost = 0, totalDelay = 0;

    for (int i = 0; i < bestLength; i++) {

        printf("R%d",best[i]);

        if (i < bestLength-1) {

            printf(" -> ");

            totalCost += graph[best[i]][best[i+1]];
            totalDelay += delay[best[i]][best[i+1]];
        }
    }

    printf("\nTransmission Cost: %d\n",totalCost);
    printf("Total Delay: %d ms\n",totalDelay);
    printf("Combined Routing Cost: %d\n",bestCost);

    return 0;
}

Q50
A tourist wants to visit eight tourist attractions in a city, starting and ending at the hotel. 
The distances between tourist locations are different. 
Develop an ACO-based tourist route recommendation system to minimize the total 
travelling distance. 
Requirements: 
• Represent tourist locations as graph nodes. 
• Define a distance matrix. 
• Implement pheromone-based route selection. 
• Apply pheromone evaporation and deposition. 
• Find the shortest visiting sequence. 
• Display the optimized tourist itinerary. 
Expected output: Shortest tourist route and total distance.
// QUESTION 50
#include <stdio.h>
#include <stdlib.h>

#define N 9
#define ANTS 30
#define ITER 100

char *name[N] = {
    "Hotel","Museum","Park","Zoo",
    "Fort","Lake","Temple","Mall","Garden"
};

int x[N] = {0,2,5,7,3,8,9,4,6};
int y[N] = {0,3,1,5,8,2,7,4,9};

int distance[N][N];

double pheromone[N][N];

int best[N+1], bestCost = 99999;

double random01() {
    return (double)rand()/RAND_MAX;
}

int choose(int u,int visited[]) {
    double weight[N] = {0};
    double total = 0;
    int last = -1;

    for (int v = 0; v < N; v++) {

        if (!visited[v]) {

            double d = distance[u][v];

            weight[v] = pheromone[u][v]/(d*d);

            total += weight[v];
            last = v;
        }
    }

    double r = random01()*total;

    for (int v = 0; v < N; v++) {

        if (weight[v] > 0) {

            r -= weight[v];

            if (r <= 0)
                return v;
        }
    }

    return last;
}

int main() {
    srand(42);

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {

            distance[i][j] =
                abs(x[i]-x[j])+abs(y[i]-y[j]);

            pheromone[i][j] = 1.0;
        }
    }

    for (int t = 0; t < ITER; t++) {

        // Evaporation
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                pheromone[i][j] *= 0.8;

        for (int a = 0; a < ANTS; a++) {

            int visited[N] = {0};
            int path[N+1];
            int cost = 0;

            path[0] = 0;
            visited[0] = 1;

            for (int i = 1; i < N; i++) {

                int u = path[i-1];
                int v = choose(u,visited);

                path[i] = v;
                visited[v] = 1;

                cost += distance[u][v];
            }

            // Return to hotel
            path[N] = 0;
            cost += distance[path[N-1]][0];

            if (cost < bestCost) {

                bestCost = cost;

                for (int i = 0; i <= N; i++)
                    best[i] = path[i];
            }

            // Deposition
            double deposit = 100.0/cost;

            for (int i = 0; i < N; i++) {

                int u = path[i];
                int v = path[i+1];

                pheromone[u][v] += deposit;
                pheromone[v][u] += deposit;
            }
        }
    }

    printf("Optimized Tourist Itinerary:\n\n");

    for (int i = 0; i <= N; i++) {

        printf("%s",name[best[i]]);

        if (i < N)
            printf(" -> ");
    }

    printf("\n\nMinimum Distance Found: %d km\n",
           bestCost);

    printf("All eight attractions visited.\n");
    printf("Tour starts and ends at the hotel.\n");

    return 0;
}


Q51
A manufacturing company has five machines and ten production jobs. Each job 
requires processing on specific machines, and the objective is to minimize the total 
production time. 
Develop an ACO-based scheduling system to identify an efficient sequence of jobs. 
Requirements: 
• Represent jobs as nodes. 
• Define processing times and job dependencies. 
• Initialize pheromone values. 
• Define heuristic information based on processing time. 
• Implement ant-based job sequence construction. 
• Apply pheromone updating. 
• Identify the sequence with minimum completion time. 
Expected output: Optimized job sequence and minimum production time.
// QUESTION 51
#include <stdio.h>
#include <stdlib.h>

#define N 10
#define M 5
#define ANTS 30
#define ITER 100

int machine[N] = {0,1,2,3,4,0,1,2,3,4};

int duration[N] = {5,3,7,4,6,2,5,3,4,2};

// -1 means no prerequisite
int dependency[N] = {
    -1,-1,-1,-1,-1,0,1,2,3,4
};

double pheromone[N][N];

int best[N], bestCost = 99999;

double random01() {
    return (double)rand()/RAND_MAX;
}

int choose(int step,int done[]) {
    double weight[N] = {0};
    double total = 0;
    int last = -1;

    for (int j = 0; j < N; j++) {

        if (done[j])
            continue;

        if (dependency[j] != -1 &&
            !done[dependency[j]])
            continue;

        weight[j] = pheromone[step][j] /
                    duration[j];

        total += weight[j];
        last = j;
    }

    double r = random01()*total;

    for (int j = 0; j < N; j++) {

        if (weight[j] > 0) {
            r -= weight[j];

            if (r <= 0)
                return j;
        }
    }

    return last;
}

int fitness(int path[],int show) {
    int machineTime[M] = {0};
    int finish[N] = {0};
    int makespan = 0;

    for (int i = 0; i < N; i++) {

        int j = path[i];
        int m = machine[j];

        int start = machineTime[m];

        if (dependency[j] != -1 &&
            finish[dependency[j]] > start)
            start = finish[dependency[j]];

        finish[j] = start+duration[j];

        machineTime[m] = finish[j];

        if (finish[j] > makespan)
            makespan = finish[j];

        if (show)
            printf("J%d\tM%d\t%d\t%d\n",
                   j+1,m+1,start,finish[j]);
    }

    return makespan;
}

int main() {
    srand(42);

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            pheromone[i][j] = 1;

    for (int t = 0; t < ITER; t++) {

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                pheromone[i][j] *= 0.8;

        for (int a = 0; a < ANTS; a++) {

            int done[N] = {0};
            int path[N];

            for (int i = 0; i < N; i++) {

                int j = choose(i,done);

                path[i] = j;
                done[j] = 1;
            }

            int cost = fitness(path,0);

            if (cost < bestCost) {

                bestCost = cost;

                for (int i = 0; i < N; i++)
                    best[i] = path[i];
            }

            for (int i = 0; i < N; i++)
                pheromone[i][path[i]] +=
                    100.0/cost;
        }
    }

    printf("Optimized Job Sequence:\n");

    for (int i = 0; i < N; i++)
        printf("J%d ",best[i]+1);

    printf("\n\nJob\tMachine\tStart\tEnd\n");

    fitness(best,1);

    printf("\nMinimum Completion Time Found: %d\n",
           bestCost);

    return 0;
}

Q52
An automated robot operates in a warehouse and must transport packages between 
storage locations while avoiding obstacles. 
Develop an ACO-based pathfinding system to identify an efficient collision-free path. 
Requirements: 
• Represent the warehouse as a 2D grid. 
• Define free cells and blocked cells. 
• Initialize pheromone values on possible movements. 
• Use distance to destination as heuristic information. 
• Implement ant movement and pheromone updating. 
• Identify the shortest feasible path. 
• Display the path on the warehouse grid. 
Expected output: Optimized robot navigation path.
// QUESTION 52
#include <stdio.h>
#include <stdlib.h>

#define R 6
#define N 36
#define ANTS 50
#define ITER 100

int grid[R][R] = {
    {0,1,0,0,0,0},
    {0,1,0,1,1,0},
    {0,1,0,0,1,0},
    {0,1,1,0,0,0},
    {0,1,1,0,0,0},
    {0,0,0,0,0,0}
};

double pheromone[N][N];

int best[N], bestLength = 99999;

int dr[] = {1,-1,0,0};
int dc[] = {0,0,1,-1};

double random01() {
    return (double)rand()/RAND_MAX;
}

int heuristic(int node) {
    return abs(5-node/R)+abs(5-node%R);
}

int choose(int u,int visited[]) {
    int r = u/R, c = u%R;

    int candidate[4], count = 0;
    double weight[4], total = 0;

    for (int k = 0; k < 4; k++) {

        int nr = r+dr[k];
        int nc = c+dc[k];

        if (nr < 0 || nr >= R ||
            nc < 0 || nc >= R)
            continue;

        int v = nr*R+nc;

        if (grid[nr][nc] || visited[v])
            continue;

        candidate[count] = v;

        weight[count] = pheromone[u][v] /
                        (1+heuristic(v));

        total += weight[count];
        count++;
    }

    if (count == 0)
        return -1;

    double x = random01()*total;

    for (int i = 0; i < count; i++) {

        x -= weight[i];

        if (x <= 0)
            return candidate[i];
    }

    return candidate[count-1];
}

int main() {
    srand(42);

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            pheromone[i][j] = 1;

    for (int t = 0; t < ITER; t++) {

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                pheromone[i][j] *= 0.8;

        for (int a = 0; a < ANTS; a++) {

            int visited[N] = {0};
            int path[N];

            int u = 0, length = 1;

            path[0] = 0;
            visited[0] = 1;

            while (u != N-1) {

                int v = choose(u,visited);

                if (v == -1)
                    break;

                path[length++] = v;
                visited[v] = 1;

                u = v;
            }

            if (u == N-1) {

                if (length < bestLength) {

                    bestLength = length;

                    for (int i = 0; i < length; i++)
                        best[i] = path[i];
                }

                for (int i = 0; i < length-1; i++)
                    pheromone[path[i]][path[i+1]]
                        += 100.0/(length-1);
            }
        }
    }

    if (bestLength == 99999) {
        printf("No path found.");
        return 0;
    }

    printf("Optimized Warehouse Path:\n\n");

    for (int i = 1; i < bestLength-1; i++)
        grid[best[i]/R][best[i]%R] = 2;

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < R; j++) {

            if (i == 0 && j == 0)
                printf("S ");

            else if (i == 5 && j == 5)
                printf("G ");

            else if (grid[i][j] == 2)
                printf("* ");

            else if (grid[i][j] == 1)
                printf("# ");

            else
                printf(". ");
        }

        printf("\n");
    }

    printf("\nPath Cost: %d steps\n",
           bestLength-1);

    return 0;
}

Q53
An electric vehicle must travel from its starting location to a destination through a city 
with multiple charging stations. The vehicle has limited battery capacity, and each 
charging station is located at a different distance. 
Develop an ACO-based route planning system to minimize travelling distance while 
ensuring sufficient battery availability. 
Requirements: 
• Represent locations and charging stations as graph nodes. 
• Define distances and energy consumption between locations. 
• Include battery capacity constraints. 
• Implement pheromone-based route selection. 
• Apply pheromone updating. 
• Identify an energy-efficient feasible route. 
Expected output: Optimized EV route with charging station selection.
// QUESTION 53
#include <stdio.h>
#include <stdlib.h>

#define N 6
#define BATTERY 10
#define ANTS 40
#define ITER 100

char *name[N] = {
    "Start","A","Charging Station 1",
    "B","Charging Station 2","Destination"
};

int charging[N] = {0,0,1,0,1,0};

int distance[N][N] = {
    {0,4,6,0,0,0},
    {4,0,3,5,0,0},
    {6,3,0,4,7,0},
    {0,5,4,0,3,8},
    {0,0,7,3,0,5},
    {0,0,0,8,5,0}
};

int energy[N][N];

double pheromone[N][N];

int best[N], bestLength;
int bestCost = 99999;

double random01() {
    return (double)rand()/RAND_MAX;
}

int choose(int u,int visited[],int battery) {
    double weight[N] = {0};
    double total = 0;
    int last = -1;

    for (int v = 0; v < N; v++) {

        if (!distance[u][v] || visited[v])
            continue;

        if (energy[u][v] > battery)
            continue;

        double d = distance[u][v];

        weight[v] = pheromone[u][v]/(d*d);

        total += weight[v];
        last = v;
    }

    if (last == -1)
        return -1;

    double r = random01()*total;

    for (int v = 0; v < N; v++) {

        if (weight[v] > 0) {

            r -= weight[v];

            if (r <= 0)
                return v;
        }
    }

    return last;
}

int main() {
    srand(42);

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {

            energy[i][j] = distance[i][j];

            pheromone[i][j] =
                distance[i][j] ? 1 : 0;
        }
    }

    for (int t = 0; t < ITER; t++) {

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                pheromone[i][j] *= 0.8;

        for (int a = 0; a < ANTS; a++) {

            int visited[N] = {0};
            int path[N];

            int u = 0, length = 1;
            int battery = BATTERY, cost = 0;

            path[0] = 0;
            visited[0] = 1;

            while (u != N-1) {

                int v = choose(u,visited,battery);

                if (v == -1)
                    break;

                battery -= energy[u][v];
                cost += distance[u][v];

                path[length++] = v;
                visited[v] = 1;

                if (charging[v])
                    battery = BATTERY;

                u = v;
            }

            if (u == N-1) {

                if (cost < bestCost) {

                    bestCost = cost;
                    bestLength = length;

                    for (int i = 0; i < length; i++)
                        best[i] = path[i];
                }

                for (int i = 0; i < length-1; i++)
                    pheromone[path[i]][path[i+1]]
                        += 100.0/cost;
            }
        }
    }

    if (bestCost == 99999) {
        printf("No battery-feasible route.");
        return 0;
    }

    printf("Optimized EV Route:\n");

    int battery = BATTERY;

    for (int i = 0; i < bestLength; i++) {

        int u = best[i];

        if (i > 0)
            battery -= energy[best[i-1]][u];

        printf("%s | Battery: %d\n",
               name[u],battery);

        if (charging[u]) {

            battery = BATTERY;

            printf("Recharged to %d units\n",
                   BATTERY);
        }
    }

    printf("\nTotal Distance: %d km\n",bestCost);

    return 0;
}


Q54
A municipality wants to establish a water distribution network connecting a central 
reservoir to multiple residential areas. Different pipeline connections have different 
installation costs. 
Develop an ACO-based optimization system to identify a low-cost network connecting 
all required locations. 
Requirements: 
• Represent water distribution points as graph nodes. 
• Define pipeline installation costs. 
• Initialize pheromone values. 
• Define heuristic information using installation costs. 
• Apply pheromone evaporation and deposition. 
• Identify a low-cost connected network. 
Expected output: Optimized pipeline network and total installation cost.
// QUESTION 54
#include <stdio.h>
#include <stdlib.h>

#define N 6
#define ANTS 30
#define ITER 100

int cost[N][N] = {
    {0,4,6,0,0,0},
    {4,0,2,5,0,0},
    {6,2,0,3,4,0},
    {0,5,3,0,2,6},
    {0,0,4,2,0,3},
    {0,0,0,6,3,0}
};

double pheromone[N][N];

int bestU[N-1], bestV[N-1];
int bestCost = 99999;

double random01() {
    return (double)rand()/RAND_MAX;
}

int main() {
    srand(42);

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            pheromone[i][j] = cost[i][j] ? 1 : 0;

    for (int t = 0; t < ITER; t++) {

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                pheromone[i][j] *= 0.8;

        for (int a = 0; a < ANTS; a++) {

            int connected[N] = {0};

            int U[N-1], V[N-1];

            int totalCost = 0, edges = 0;

            connected[0] = 1;

            while (edges < N-1) {

                double weight[N][N] = {0};
                double total = 0;

                int u = -1, v = -1;

                for (int i = 0; i < N; i++) {
                    for (int j = 0; j < N; j++) {

                        if (connected[i] &&
                            !connected[j] &&
                            cost[i][j]) {

                            double d = cost[i][j];

                            weight[i][j] =
                                pheromone[i][j]/(d*d);

                            total += weight[i][j];
                            u = i;
                            v = j;
                        }
                    }
                }

                if (u == -1)
                    break;

                double r = random01()*total;
                int found = 0;

                for (int i = 0; i < N && !found; i++) {
                    for (int j = 0; j < N; j++) {

                        if (weight[i][j] > 0) {

                            r -= weight[i][j];

                            if (r <= 0) {
                                u = i;
                                v = j;
                                found = 1;
                                break;
                            }
                        }
                    }
                }

                U[edges] = u;
                V[edges] = v;

                edges++;

                connected[v] = 1;

                totalCost += cost[u][v];
            }

            if (edges != N-1)
                continue;

            if (totalCost < bestCost) {

                bestCost = totalCost;

                for (int i = 0; i < N-1; i++) {
                    bestU[i] = U[i];
                    bestV[i] = V[i];
                }
            }

            for (int i = 0; i < N-1; i++) {

                int u = U[i], v = V[i];

                pheromone[u][v] += 100.0/totalCost;
                pheromone[v][u] += 100.0/totalCost;
            }
        }
    }

    if (bestCost == 99999) {
        printf("No connected network found.");
        return 0;
    }

    printf("Optimized Pipeline Network:\n");
    printf("Node 0 = Reservoir\n\n");

    for (int i = 0; i < N-1; i++) {

        int u = bestU[i], v = bestV[i];

        printf("Node %d -> Node %d | Cost: %d\n",
               u,v,cost[u][v]);
    }

    printf("\nTotal Installation Cost: %d\n",
           bestCost);

    return 0;
}

Q55
A machine learning dataset contains 20 features. Some features are irrelevant or 
redundant and increase the complexity of the classification model. 
Develop an ACO-based feature selection system to identify an optimal subset of 
features. 
Requirements: 
• Represent features as nodes in a feature selection process. 
• Allow each ant to construct a candidate feature subset. 
• Define fitness using classification accuracy and number of selected features. 
• Update pheromone values based on solution quality.
• Identify the best feature subset. 
• Compare classification performance using all features and selected features. 
Expected output: Optimal feature subset and classification accuracy. 
// QUESTION 55
#include <stdio.h>
#include <stdlib.h>

#define N 20
#define SAMPLES 100
#define TRAIN 60
#define ANTS 30
#define ITER 100

double data[SAMPLES][N];
double mean[2][N];

int label[SAMPLES];

double pheromone[N][2];

int best[N];
double bestCost = 99999;

double random01() {
    return (double)rand()/RAND_MAX;
}

int countFeatures(int a[]) {
    int count = 0;

    for (int i = 0; i < N; i++)
        count += a[i];

    return count;
}

double accuracy(int a[]) {
    int correct = 0;

    for (int s = TRAIN; s < SAMPLES; s++) {

        double d0 = 0, d1 = 0;

        for (int i = 0; i < N; i++) {

            if (a[i]) {

                double x = data[s][i]-mean[0][i];
                double y = data[s][i]-mean[1][i];

                d0 += x*x;
                d1 += y*y;
            }
        }

        int predicted = d1 < d0 ? 1 : 0;

        if (predicted == label[s])
            correct++;
    }

    return 100.0*correct/(SAMPLES-TRAIN);
}

double fitness(int a[]) {
    if (countFeatures(a) == 0)
        return 99999;

    return 100-accuracy(a)+0.5*countFeatures(a);
}

int main() {
    srand(42);

    int count[2] = {0};

    for (int s = 0; s < SAMPLES; s++) {

        label[s] = s%2;

        for (int i = 0; i < N; i++) {

            data[s][i] = random01();

            if (i < 4)
                data[s][i] += label[s]*0.8;

            if (s < TRAIN)
                mean[label[s]][i] += data[s][i];
        }

        if (s < TRAIN)
            count[label[s]]++;
    }

    for (int c = 0; c < 2; c++)
        for (int i = 0; i < N; i++)
            mean[c][i] /= count[c];

    for (int i = 0; i < N; i++)
        pheromone[i][0] = pheromone[i][1] = 1;

    for (int t = 0; t < ITER; t++) {

        for (int i = 0; i < N; i++) {
            pheromone[i][0] *= 0.8;
            pheromone[i][1] *= 0.8;
        }

        for (int a = 0; a < ANTS; a++) {

            int subset[N];

            for (int i = 0; i < N; i++) {

                double probability =
                    pheromone[i][1] /
                    (pheromone[i][0]+pheromone[i][1]);

                subset[i] = random01() < probability;
            }

            if (countFeatures(subset) == 0)
                subset[rand()%N] = 1;

            double cost = fitness(subset);

            if (cost < bestCost) {

                bestCost = cost;

                for (int i = 0; i < N; i++)
                    best[i] = subset[i];
            }
        }

        // Reinforce best feature subset
        for (int i = 0; i < N; i++) {

            pheromone[i][best[i]] +=
                10.0/(1+bestCost);

            if (pheromone[i][0] < 0.1)
                pheromone[i][0] = 0.1;

            if (pheromone[i][1] < 0.1)
                pheromone[i][1] = 0.1;
        }
    }

    int all[N];

    for (int i = 0; i < N; i++)
        all[i] = 1;

    printf("Before Feature Selection:\n");

    printf("Feature Count: %d\n",N);
    printf("Accuracy: %.2f%%\n",accuracy(all));

    printf("\nAfter Feature Selection:\n");

    printf("Selected Features: ");

    for (int i = 0; i < N; i++)
        if (best[i])
            printf("F%d ",i+1);

    printf("\nFeature Count: %d\n",
           countFeatures(best));

    printf("Accuracy: %.2f%%\n",accuracy(best));

    return 0;
}


Q56
A medical imaging application needs to segment an image into multiple regions based 
on pixel intensity. 
Develop an ACO-based image segmentation system to identify suitable intensity 
thresholds. 
Requirements: 
• Represent candidate threshold combinations as solutions. 
• Define fitness using segmentation quality. 
• Allow ants to construct threshold combinations. 
• Update pheromone values based on segmentation performance. 
• Display the original and segmented images. 
• Compare segmentation results. 
Expected output: Segmented image with optimized threshold values. 
// QUESTION 56
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define ANTS 40
#define ITER 100
#define LEVELS 255

int image[N][N] = {
    {10,20,30,100,110},
    {15,25,40,120,130},
    {20,35,45,140,150},
    {180,190,200,210,220},
    {185,195,205,230,240}
};

double pheromone[2][LEVELS];

int best1 = 70, best2 = 165;
double bestScore = -1;

double random01() {
    return (double)rand()/RAND_MAX;
}

double fitness(int t1,int t2) {

    double sum[3] = {0};
    int count[3] = {0};

    double total = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {

            int pixel = image[i][j];

            int c = pixel <= t1 ? 0 :
                    pixel <= t2 ? 1 : 2;

            count[c]++;
            sum[c] += pixel;
            total += pixel;
        }
    }

    double mean = total/(N*N);
    double variance = 0;

    for (int c = 0; c < 3; c++) {

        if (count[c] == 0)
            return -1;

        double mc = sum[c]/count[c];

        double weight = (double)count[c]/(N*N);

        variance += weight*(mc-mean)*(mc-mean);
    }

    return variance;
}

int choose(int k) {

    double total = 0;

    for (int i = 0; i < LEVELS; i++)
        total += pheromone[k][i];

    double r = random01()*total;

    for (int i = 0; i < LEVELS; i++) {

        r -= pheromone[k][i];

        if (r <= 0)
            return i;
    }

    return LEVELS-1;
}

int main() {
    srand(42);

    for (int k = 0; k < 2; k++)
        for (int i = 0; i < LEVELS; i++)
            pheromone[k][i] = 1;

    bestScore = fitness(best1,best2);

    for (int t = 0; t < ITER; t++) {

        for (int k = 0; k < 2; k++)
            for (int i = 0; i < LEVELS; i++)
                pheromone[k][i] *= 0.9;

        for (int a = 0; a < ANTS; a++) {

            int t1 = choose(0);
            int t2 = choose(1);

            if (t1 > t2) {
                int temp = t1;
                t1 = t2;
                t2 = temp;
            }

            double score = fitness(t1,t2);

            if (score > bestScore) {

                bestScore = score;
                best1 = t1;
                best2 = t2;
            }
        }

        pheromone[0][best1] += bestScore/1000;
        pheromone[1][best2] += bestScore/1000;
    }

    printf("Optimized Thresholds: %d, %d\n",
           best1,best2);

    printf("\nOriginal Image:\n");

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf("%4d",image[i][j]);

        printf("\n");
    }

    printf("\nSegmented Image:\n");

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {

            int pixel = image[i][j];

            int value = pixel <= best1 ? 0 :
                        pixel <= best2 ? 128 : 255;

            printf("%4d",value);
        }

        printf("\n");
    }

    printf("\nInitial Segmentation Fitness: %.2f\n",
           fitness(50,100));

    printf("Optimized Segmentation Fitness: %.2f\n",
           bestScore);

    return 0;
}


Q57
 A telecom company wants to install communication towers in a city to provide 
maximum geographical coverage at minimum installation cost. 
Develop an ACO-based tower placement system. 
Requirements: 
• Represent possible tower locations as nodes. 
• Define coverage areas and installation costs. 
• Define fitness based on coverage and cost. 
• Apply pheromone-based solution construction. 
• Update pheromone values based on solution quality. 
• Identify suitable tower locations. 
Expected output: Optimized tower placement and coverage percentage. 
// QUESTION 57
#include <stdio.h>
#include <stdlib.h>

#define N 8
#define AREAS 20
#define ANTS 30
#define ITER 100

int x[N] = {1,3,5,7,9,2,6,8};
int y[N] = {1,4,2,4,1,8,8,7};

int cost[N] = {5,7,4,6,5,8,6,7};

double pheromone[N][2];

int best[N];
double bestScore = -99999;

double random01() {
    return (double)rand()/RAND_MAX;
}

int coverage(int a[]) {

    int covered = 0;

    for (int p = 0; p < AREAS; p++) {

        int px = (p%5)*2;
        int py = (p/5)*3;

        for (int i = 0; i < N; i++) {

            if (!a[i])
                continue;

            int dx = px-x[i];
            int dy = py-y[i];

            // Tower coverage radius = 3
            if (dx*dx+dy*dy <= 9) {

                covered++;
                break;
            }
        }
    }

    return covered;
}

int installationCost(int a[]) {

    int total = 0;

    for (int i = 0; i < N; i++)
        if (a[i])
            total += cost[i];

    return total;
}

double fitness(int a[]) {

    return 100*coverage(a)-installationCost(a);
}

int main() {
    srand(42);

    for (int i = 0; i < N; i++)
        pheromone[i][0] = pheromone[i][1] = 1;

    for (int t = 0; t < ITER; t++) {

        for (int i = 0; i < N; i++) {

            pheromone[i][0] *= 0.8;
            pheromone[i][1] *= 0.8;
        }

        for (int a = 0; a < ANTS; a++) {

            int selected[N];

            for (int i = 0; i < N; i++) {

                double p = pheromone[i][1] /
                    (pheromone[i][0]+pheromone[i][1]);

                selected[i] = random01() < p;
            }

            double score = fitness(selected);

            if (score > bestScore) {

                bestScore = score;

                for (int i = 0; i < N; i++)
                    best[i] = selected[i];
            }
        }

        for (int i = 0; i < N; i++) {

            pheromone[i][best[i]] +=
                1+bestScore/2000;

            if (pheromone[i][0] < 0.1)
                pheromone[i][0] = 0.1;

            if (pheromone[i][1] < 0.1)
                pheromone[i][1] = 0.1;
        }
    }

    int count = 0;

    printf("Optimized Tower Placement:\n");

    for (int i = 0; i < N; i++) {

        if (best[i]) {

            printf("Tower %d at (%d,%d), Cost: %d\n",
                   i+1,x[i],y[i],cost[i]);

            count++;
        }
    }

    printf("\nNumber of Towers: %d\n",count);

    printf("Coverage: %.2f%%\n",
           100.0*coverage(best)/AREAS);

    printf("Installation Cost: %d\n",
           installationCost(best));

    return 0;
}


Q58
A university needs to schedule examinations for multiple subjects across available 
time slots. Some subjects have common students and cannot be conducted 
simultaneously. 
Develop an ACO-based examination timetable optimization system. 
Requirements: 
• Represent subjects and available time slots. 
• Allow ants to construct candidate timetables. 
• Define a fitness function based on examination conflicts. 
• Penalize simultaneous examinations for subjects having common students. 
• Apply pheromone updating. 
• Generate a timetable with minimum conflicts. 
Expected output: Optimized examination timetable. 
// QUESTION 58
#include <stdio.h>
#include <stdlib.h>

#define N 10
#define SLOTS 15
#define ANTS 30
#define ITER 100

char *subject[N] = {
    "AI","CN","DBMS","OS","ML",
    "Maths","Java","Python","SE","DS"
};

int conflict[N][N];

double pheromone[N][SLOTS];

int best[N], bestCost = 99999;

double random01() {
    return (double)rand()/RAND_MAX;
}

int fitness(int a[]) {

    int count = 0;

    for (int i = 0; i < N; i++)
        for (int j = i+1; j < N; j++)
            if (conflict[i][j] &&
                a[i] == a[j])
                count++;

    return count;
}

int choose(int subject,int schedule[]) {

    double weight[SLOTS], total = 0;

    for (int s = 0; s < SLOTS; s++) {

        int clashes = 0;

        for (int j = 0; j < subject; j++)
            if (conflict[subject][j] &&
                schedule[j] == s)
                clashes++;

        weight[s] = pheromone[subject][s] /
                    (1+10*clashes);

        total += weight[s];
    }

    double r = random01()*total;

    for (int s = 0; s < SLOTS; s++) {

        r -= weight[s];

        if (r <= 0)
            return s;
    }

    return SLOTS-1;
}

int main() {
    srand(42);

    for (int i = 0; i < N; i++) {
        for (int j = i+1; j < N; j++) {

            if ((i+j)%3 == 0 || j == i+1)
                conflict[i][j] = conflict[j][i] = 1;
        }
    }

    for (int i = 0; i < N; i++)
        for (int s = 0; s < SLOTS; s++)
            pheromone[i][s] = 1;

    for (int t = 0; t < ITER; t++) {

        for (int i = 0; i < N; i++)
            for (int s = 0; s < SLOTS; s++)
                pheromone[i][s] *= 0.8;

        for (int a = 0; a < ANTS; a++) {

            int schedule[N];

            for (int i = 0; i < N; i++)
                schedule[i] = choose(i,schedule);

            int cost = fitness(schedule);

            if (cost < bestCost) {

                bestCost = cost;

                for (int i = 0; i < N; i++)
                    best[i] = schedule[i];
            }

            for (int i = 0; i < N; i++)
                pheromone[i][schedule[i]] +=
                    10.0/(1+cost);
        }

        if (bestCost == 0)
            break;
    }

    printf("Optimized Examination Timetable:\n");

    printf("Subject\tDay\tSlot\n");

    for (int i = 0; i < N; i++)
        printf("%s\t%d\t%d\n",
               subject[i],best[i]/3+1,best[i]%3+1);

    printf("\nTotal Conflicts: %d\n",bestCost);

    if (bestCost == 0)
        printf("Conflict-Free Timetable Generated!");

    return 0;
}

Q59
Real-world scenario: An autonomous robot must transport a package from a storage 
location to a dispatch station while avoiding obstacles. 
Problem statement 
A warehouse is represented as a 6 × 6 grid. 
• 0 represents a free cell. 
• 1 represents an obstacle. 
• S represents the starting position. 
• G represents the goal position. 
The robot can move in four directions: up, down, left and right. 
Implement a A* search-based navigation system to find a path from S to G. 
// QUESTION 59
#include <stdio.h>
#include <stdlib.h>

#define R 6
#define N 36
#define INF 99999

int grid[R][R] = {
    {0,1,0,0,0,0},
    {0,1,0,1,1,0},
    {0,1,0,0,1,0},
    {0,1,1,0,0,0},
    {0,1,1,0,0,0},
    {0,0,0,0,0,0}
};

int g[N], parent[N], closed[N] = {0};

int dr[] = {1,-1,0,0};
int dc[] = {0,0,1,-1};

int heuristic(int node) {

    return abs(5-node/R)+abs(5-node%R);
}

int main() {

    int start = 0, goal = 35;

    for (int i = 0; i < N; i++) {

        g[i] = INF;
        parent[i] = -1;
    }

    g[start] = 0;

    while (1) {

        int u = -1, min = INF;

        // Select minimum f = g + h
        for (int i = 0; i < N; i++) {

            if (!closed[i] && g[i] != INF &&
                g[i]+heuristic(i) < min) {

                min = g[i]+heuristic(i);
                u = i;
            }
        }

        if (u == -1) {
            printf("No path found.");
            return 0;
        }

        closed[u] = 1;

        printf("Exploring (%d,%d), f = %d\n",
               u/R,u%R,min);

        if (u == goal)
            break;

        int r = u/R, c = u%R;

        for (int k = 0; k < 4; k++) {

            int nr = r+dr[k];
            int nc = c+dc[k];

            if (nr < 0 || nr >= R ||
                nc < 0 || nc >= R)
                continue;

            int v = nr*R+nc;

            if (grid[nr][nc] || closed[v])
                continue;

            if (g[u]+1 < g[v]) {

                g[v] = g[u]+1;
                parent[v] = u;
            }
        }
    }

    int path[N], length = 0;

    for (int u = goal; u != -1; u = parent[u])
        path[length++] = u;

    printf("\nShortest Path:\n");

    for (int i = length-1; i >= 0; i--) {

        int u = path[i];

        printf("(%d,%d) ",u/R,u%R);

        if (u != start && u != goal)
            grid[u/R][u%R] = 2;
    }

    printf("\n\nWarehouse Grid:\n");

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < R; j++) {

            if (i == 0 && j == 0)
                printf("S ");

            else if (i == 5 && j == 5)
                printf("G ");

            else if (grid[i][j] == 2)
                printf("* ");

            else
                printf("%d ",grid[i][j]);
        }

        printf("\n");
    }

    printf("\nPath Cost: %d\n",g[goal]);

    return 0;
}

Q60
Real-world scenario: An autonomous robot must transport a package from a storage 
location to a dispatch station while avoiding obstacles. 
Problem statement 
A warehouse is represented as a 6 × 6 grid. 
• 0 represents a free cell. 
• 1 represents an obstacle. 
• S represents the starting position. 
• G represents the goal position. 
The robot can move in four directions: up, down, left and right. 
Implement a Best first search-based navigation system to find a path from S to G.
// QUESTION 60
#include <stdio.h>
#include <stdlib.h>

#define R 6
#define N 36
#define INF 99999

int grid[R][R] = {
    {0,1,0,0,0,0},
    {0,1,0,1,1,0},
    {0,1,0,0,1,0},
    {0,1,1,0,0,0},
    {0,1,1,0,0,0},
    {0,0,0,0,0,0}
};

int open[N] = {0};
int closed[N] = {0};
int parent[N];

int dr[] = {1,-1,0,0};
int dc[] = {0,0,1,-1};

int heuristic(int node) {

    return abs(5-node/R)+abs(5-node%R);
}

int main() {

    int start = 0, goal = 35;

    for (int i = 0; i < N; i++)
        parent[i] = -1;

    open[start] = 1;

    while (1) {

        int u = -1, min = INF;

        // Select minimum heuristic
        for (int i = 0; i < N; i++) {

            if (open[i] && !closed[i] &&
                heuristic(i) < min) {

                min = heuristic(i);
                u = i;
            }
        }

        if (u == -1) {
            printf("No path found.");
            return 0;
        }

        open[u] = 0;
        closed[u] = 1;

        printf("Exploring (%d,%d), h = %d\n",
               u/R,u%R,min);

        if (u == goal)
            break;

        int r = u/R, c = u%R;

        for (int k = 0; k < 4; k++) {

            int nr = r+dr[k];
            int nc = c+dc[k];

            if (nr < 0 || nr >= R ||
                nc < 0 || nc >= R)
                continue;

            int v = nr*R+nc;

            if (grid[nr][nc] ||
                closed[v] || open[v])
                continue;

            open[v] = 1;
            parent[v] = u;
        }
    }

    int path[N], length = 0;

    for (int u = goal; u != -1; u = parent[u])
        path[length++] = u;

    printf("\nPath Found:\n");

    for (int i = length-1; i >= 0; i--) {

        int u = path[i];

        printf("(%d,%d) ",u/R,u%R);

        if (u != start && u != goal)
            grid[u/R][u%R] = 2;
    }

    printf("\n\nWarehouse Grid:\n");

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < R; j++) {

            if (i == 0 && j == 0)
                printf("S ");

            else if (i == 5 && j == 5)
                printf("G ");

            else if (grid[i][j] == 2)
                printf("* ");

            else
                printf("%d ",grid[i][j]);
        }

        printf("\n");
    }

    printf("\nPath Cost: %d\n",length-1);

    return 0;
}


Q61
Real-world scenario: A college timetable generator must assign courses to available 
time slots without violating scheduling constraints. 
Problem statement 
A department must schedule five courses: 
Course Faculty Student group 
AI Faculty A Group 1 
CN Faculty B Group 1 
DBMS Faculty A Group 2 
OS Faculty C Group 2 
ML Faculty B Group 3 
There are four available time slots and three classrooms. 
The same faculty member or student group cannot attend two courses simultaneously. 
Tasks 
 Implement a search algorithm to generate a valid timetable.
// QUESTION 61
#include <stdio.h>

#define N 5
#define SLOTS 4
#define ROOMS 3

char *course[N] = {
    "AI","CN","DBMS","OS","ML"
};

int faculty[N] = {0,1,0,2,1};
int group[N] = {1,1,2,2,3};

int slot[N], room[N];

int valid(int c,int s,int r) {

    for (int i = 0; i < c; i++) {

        if (slot[i] == s) {

            if (room[i] == r)
                return 0;

            if (faculty[i] == faculty[c])
                return 0;

            if (group[i] == group[c])
                return 0;
        }
    }

    return 1;
}

int search(int c) {

    if (c == N)
        return 1;

    for (int s = 0; s < SLOTS; s++) {
        for (int r = 0; r < ROOMS; r++) {

            if (valid(c,s,r)) {

                slot[c] = s;
                room[c] = r;

                if (search(c+1))
                    return 1;

                slot[c] = -1;
                room[c] = -1;
            }
        }
    }

    return 0;
}

int main() {

    if (search(0)) {

        printf("Timetable using DFS Search:\n\n");

        printf("Course\tFaculty\tGroup\tSlot\tRoom\n");

        for (int i = 0; i < N; i++) {

            printf("%s\t%c\t%d\t%d\t%d\n",
                   course[i],
                   'A'+faculty[i],
                   group[i],
                   slot[i]+1,
                   room[i]+1);
        }

        printf("\nValid Timetable Generated!");
    }

    else {
        printf("No valid timetable exists.");
    }

    return 0;
}


Q62
Real-world scenario: A college timetable generator must assign courses to available 
time slots without violating scheduling constraints. 
Problem statement 
A department must schedule five courses: 
Course Faculty Student group 
AI Faculty A Group 1 
CN Faculty B Group 1 
DBMS Faculty A Group 2 
OS Faculty C Group 2 
ML Faculty B Group 3 
There are four available time slots and three classrooms. 
The same faculty member or student group cannot attend two courses simultaneously. 
Tasks 
 Implement a CSP algorithm to generate a valid timetable. 
// QUESTION 62
#include <stdio.h>

#define N 5
#define SLOTS 4
#define ROOMS 3
#define DOMAIN 12

char *course[N] = {
    "AI","CN","DBMS","OS","ML"
};

int faculty[N] = {0,1,0,2,1};
int group[N] = {1,1,2,2,3};

// Domain value = slot * ROOMS + room
int assignment[N];

int safe(int c,int value) {

    int s = value/ROOMS;
    int r = value%ROOMS;

    for (int i = 0; i < N; i++) {

        if (i == c || assignment[i] == -1)
            continue;

        int otherSlot = assignment[i]/ROOMS;
        int otherRoom = assignment[i]%ROOMS;

        if (s == otherSlot) {

            if (r == otherRoom)
                return 0;

            if (faculty[i] == faculty[c])
                return 0;

            if (group[i] == group[c])
                return 0;
        }
    }

    return 1;
}

// Minimum Remaining Values
int selectVariable() {

    int best = -1;
    int minimum = DOMAIN+1;

    for (int i = 0; i < N; i++) {

        if (assignment[i] != -1)
            continue;

        int count = 0;

        for (int v = 0; v < DOMAIN; v++)
            if (safe(i,v))
                count++;

        if (count < minimum) {

            minimum = count;
            best = i;
        }
    }

    return best;
}

int solve() {

    int c = selectVariable();

    if (c == -1)
        return 1;

    for (int v = 0; v < DOMAIN; v++) {

        if (safe(c,v)) {

            assignment[c] = v;

            if (solve())
                return 1;

            assignment[c] = -1;
        }
    }

    return 0;
}

int main() {

    for (int i = 0; i < N; i++)
        assignment[i] = -1;

    if (solve()) {

        printf("CSP Timetable:\n\n");

        printf("Course\tFaculty\tGroup\tSlot\tRoom\n");

        for (int i = 0; i < N; i++) {

            printf("%s\t%c\t%d\t%d\t%d\n",
                   course[i],
                   'A'+faculty[i],
                   group[i],
                   assignment[i]/ROOMS+1,
                   assignment[i]%ROOMS+1);
        }

        printf("\nAll Constraints Satisfied!");
    }

    else {
        printf("No valid timetable exists.");
    }

    return 0;
}
