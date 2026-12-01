#include <iostream>
#include <cmath>
#include <stdexcept>
#include <utility>
#include "../include/jacobi.hpp"
#include "../include/source.hpp"
#include "../include/physical_constrains.hpp"
#include "../include/physical_grid.hpp"

void printJacobiInfo(bool converged, int iterations, double finalUpdate) {
    std::cout << "\nJacobi execution informations:";
    if (converged == true) {
        std::cout << "\nSolution calculated in "
        << iterations << " iterations with a maximum residual error of "
        << finalUpdate << "." << std::endl;
    } else {
        std::cout << "\nJacobi didn't converge with used conditions. After "
        << iterations << " iterations the maximum redual error is "
        << finalUpdate << "." << std::endl;
    }
}

void getJacobiSolution(Grid& grid, double tolerance, std::size_t maxIterations) {

    std::size_t nx = grid.getTotColumns();
    std::size_t ny = grid.getTotRows();

    if(nx < 3 || ny < 3 || tolerance <= 0 || !std::isfinite(tolerance) || maxIterations == 0){
        throw std::invalid_argument("Invalid Jacobi parameters");
    }

    if(K <= 0 || H <= 0 || L_X <= 0 || L_Y <= 0 ||
       !std::isfinite(K) || !std::isfinite(H) || !std::isfinite(L_X) ||
       !std::isfinite(L_Y) || !std::isfinite(T_AMB)){
        throw std::invalid_argument("Invalid physical parameters");
    }
    Grid oldGrid(nx, ny);
    Grid newGrid(nx, ny);

    oldGrid = grid;

    double dx = L_X / (nx-1);
    double dy = L_Y / (ny-1);
    double ax = K / (dx*dx);
    double ay = K / (dy*dy);
    double denominator = 2*(ax+ay) + H;
    std::size_t k = 0;
    double maxChange = 0;
    bool converged = false;
    
    while (k < maxIterations){
        maxChange = 0;

        for(std::size_t j=1; j<ny-1; j++){
            for(std::size_t i=1; i<nx-1; i++){
                double left = oldGrid.getValue(i-1, j);
                double right = oldGrid.getValue(i+1, j);
                double top = oldGrid.getValue(i, j+1);
                double bottom = oldGrid.getValue(i, j-1);
                double q = unif.getEnergy(i*dx, j*dy);
                
                double newValue = (q + H*T_AMB +
                    ax*(left+right) + ay*(top+bottom)) / denominator;

                newGrid.setValue(i,j,newValue);

                double change = std::abs(newValue-oldGrid.getValue(i,j));

                if(change > maxChange){
                    maxChange = change;
                }
            }
        }
        
        k++;

        if(maxChange <= tolerance){
            converged = true;
            
            // Update the values of the object
            grid = oldGrid;
            break;
        }

        // Swaps the two matrices (better than just putting oldGrid = newGrid
        // since swap changes pointers instead of copying elements)
        std::swap(oldGrid,newGrid);
    }

    // Print Jacobi execution informations
    // and execution results if the method converged
    printJacobiInfo(converged, k, maxChange);
    if ( converged ) {        
        // Print the result
        grid.printMatrix();
        grid.printTemperatureInfo();
    }
}
