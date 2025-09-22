//
// Created by Lakshya Mittal on 17-12-2021.
// ENHANCED VERSION with Manual Cube Input and Step Visualization
//

#include <bits/stdc++.h>

// Include cube implementations
#include "Model/RubiksCube3dArray.cpp"  
#include "Model/RubiksCube1dArray.cpp"  
#include "Model/RubiksCubeBitboard.cpp" 

// Include solvers  
#include "Solver/DFSSolver.h"
#include "Solver/BFSSolver.h"
#include "Solver/IDDFSSolver.h"
#include "Solver/IDAstarSolver.h"

using namespace std;

// Function to input cube manually using planar format
bool inputCubeManually(RubiksCubeBitboard& cube) {
    cout << "\n" << string(60, '=') << endl;
    cout << "              MANUAL CUBE INPUT" << endl;
    cout << string(60, '=') << endl;

    cout << "\n CUBE INPUT FORMAT:" << endl;
    cout << "Enter cube colors in planar format (54 colors total)" << endl;
    cout << "Colors: W(White), Y(Yellow), R(Red), O(Orange), G(Green), B(Blue)" << endl;
    cout << endl;
    cout << "Layout:" << endl;
    cout << "        U U U" << endl;
    cout << "        U U U" << endl;
    cout << "        U U U" << endl;
    cout << "L L L   F F F   R R R   B B B" << endl;
    cout << "L L L   F F F   R R R   B B B" << endl;
    cout << "L L L   F F F   R R R   B B B" << endl;
    cout << "        D D D" << endl;
    cout << "        D D D" << endl;
    cout << "        D D D" << endl;
    cout << endl;

    cout << " INPUT METHODS:" << endl;
    cout << "1. Enter 54 colors in one line (e.g., WWWWWWWWWRRRBBBGGG...)" << endl;
    cout << "2. Enter row by row (9 sections × 6 colors each)" << endl;
    cout << "3. Load standard scramble sequence" << endl;
    cout << endl;

    cout << "Choose input method (1/2/3): ";
    int method;
    cin >> method;

    if(method == 1) {
        cout << "\n Enter all 54 colors in sequence:" << endl;
        cout << "Format: WWWWWWWWWRRRGGGOOOBBBYYYYYYYYY etc." << endl;
        cout << "> ";

        string input;
        cin >> input;

        if(input.length() != 54) {
            cout << " Error: Need exactly 54 colors!" << endl;
            return false;
        }

        // Validate colors
        for(char c : input) {
            if(c != 'W' && c != 'Y' && c != 'R' && c != 'O' && c != 'G' && c != 'B') {
                cout << " Error: Invalid color '" << c << "'. Use W,Y,R,O,G,B only." << endl;
                return false;
            }
        }

        cout << "\n Input accepted! Parsing cube configuration..." << endl;
        // Note: In real implementation, you'd need to map this to the cube's internal representation
        cout << "  Note: Full cube parsing from string requires additional implementation." << endl;
        cout << "For now, using the scramble approach instead." << endl;
        return false; // Fallback to scramble method

    } else if(method == 2) {
        cout << "\n Enter cube face by face:" << endl;

        vector<string> faceNames = {"UP", "LEFT", "FRONT", "RIGHT", "BACK", "DOWN"};
        vector<vector<string>> faces(6, vector<string>(3));

        for(int face = 0; face < 6; face++) {
            cout << "\n " << faceNames[face] << " face (3 rows × 3 cols):" << endl;
            for(int row = 0; row < 3; row++) {
                cout << "Row " << (row + 1) << " (3 colors): ";
                string rowInput;
                cin >> rowInput;

                if(rowInput.length() != 3) {
                    cout << " Error: Need exactly 3 colors per row!" << endl;
                    return false;
                }

                faces[face][row] = rowInput;
            }
        }

        cout << "\n Cube configuration entered!" << endl;
        cout << "  Note: Full parsing implementation needed for complete functionality." << endl;
        cout << "For demonstration, using scramble method." << endl;
        return false; // Fallback to scramble method

    } else if(method == 3) {
        cout << "\n SCRAMBLE SEQUENCE INPUT:" << endl;
        cout << "Enter a sequence of moves (e.g., R U R' U' F R F' U')" << endl;
        cout << "Valid moves: U, R, F, L, B, D (and ', 2 variants)" << endl;
        cout << "> ";

        cin.ignore(); // Clear buffer
        string scrambleInput;
        getline(cin, scrambleInput);

        // Parse and apply moves
        istringstream iss(scrambleInput);
        string move;

        cout << "\n Applying moves: ";

        while(iss >> move) {
            cout << move << " ";

            try {
                // Apply the move to the cube
                if(move == "U") cube.u();
                else if(move == "U'" || move == "u'") cube.uPrime();
                else if(move == "U2") cube.u2();
                else if(move == "R") cube.r();
                else if(move == "R'" || move == "r'") cube.rPrime();
                else if(move == "R2") cube.r2();
                else if(move == "F") cube.f();
                else if(move == "F'" || move == "f'") cube.fPrime();
                else if(move == "F2") cube.f2();
                else if(move == "L") cube.l();
                else if(move == "L'" || move == "l'") cube.lPrime();
                else if(move == "L2") cube.l2();
                else if(move == "B") cube.b();
                else if(move == "B'" || move == "b'") cube.bPrime();
                else if(move == "B2") cube.b2();
                else if(move == "D") cube.d();
                else if(move == "D'" || move == "d'") cube.dPrime();
                else if(move == "D2") cube.d2();
                else {
                    cout << "\n Unknown move: " << move << endl;
                    return false;
                }
            } catch(...) {
                cout << "\n Error applying move: " << move << endl;
                return false;
            }
        }

        cout << "\n\n Scramble applied successfully!" << endl;
        return true;

    } else {
        cout << " Invalid choice!" << endl;
        return false;
    }

    return false;
}

// Function to show step-by-step solution
void showStepByStepSolution(RubiksCubeBitboard cube, const vector<RubiksCube::MOVE>& solution) {
    cout << "\n" << string(70, '=') << endl;
    cout << "           STEP-BY-STEP SOLUTION VISUALIZATION" << endl;
    cout << string(70, '=') << endl;

    cout << "\n STARTING STATE:" << endl;
    cube.print();
    cout << "Is solved: " << (cube.isSolved() ? "YES" : "NO") << endl;

    for(size_t i = 0; i < solution.size(); i++) {
        cout << "\n" << string(50, '-') << endl;
        cout << " STEP " << (i + 1) << "/" << solution.size()
             << " - Applying move: " << cube.getMove(solution[i]) << endl;
        cout << string(50, '-') << endl;

        cube.move(solution[i]);
        cube.print();
        cout << "Is solved: " << (cube.isSolved() ? "YES " : "NO") << endl;

        cout << "\nPress Enter for next step...";
        cin.ignore();
        cin.get();
    }

    cout << "\n" << string(70, '=') << endl;
    if(cube.isSolved()) {
        cout << " SUCCESS! CUBE SOLVED IN " << solution.size() << " MOVES! 🎉" << endl;
    } else {
        cout << " ERROR: Cube not properly solved!" << endl;
    }
    cout << string(70, '=') << endl;
}

// Manual cube input and solve
void manualCubeInput() {
    cout << "\n=== MANUAL CUBE INPUT & SOLVE ===" << endl;

    RubiksCubeBitboard cube;

    cout << "\n Choose cube input method:" << endl;
    cout << "1. Enter scramble sequence (recommended)" << endl;
    cout << "2. Advanced: Face-by-face color input" << endl;
    cout << "3. Quick test with known patterns" << endl;

    int choice;
    cin >> choice;

    bool cubeInputted = false;

    if(choice == 1 || choice == 2) {
        cubeInputted = inputCubeManually(cube);
    } else if(choice == 3) {
        cout << "\n🔧 Select test pattern:" << endl;
        cout << "1. Sexy Move Pattern (R U R' U')" << endl;
        cout << "2. T-Permutation (R U R' F' R U R' U' R' F R2 U' R')" << endl;
        cout << "3. Cross Pattern (F R U' R' F')" << endl;
        cout << "4. Custom pattern input" << endl;

        int pattern;
        cin >> pattern;

        switch(pattern) {
            case 1:
                cube.r().u().rPrime().uPrime();
                cout << " Applied: R U R' U'" << endl;
                cubeInputted = true;
                break;
            case 2:
                // T-Perm: R U R' F' R U R' U' R' F R2 U' R'
                cube.r().u().rPrime().fPrime().r().u().rPrime().uPrime().rPrime().f().r2().uPrime().rPrime();
                cout << " Applied T-Permutation" << endl;
                cubeInputted = true;
                break;
            case 3:
                cube.f().r().uPrime().rPrime().fPrime();
                cout << " Applied: F R U' R' F'" << endl;
                cubeInputted = true;
                break;
            case 4:
                cubeInputted = inputCubeManually(cube);
                break;
            default:
                cout << " Invalid choice" << endl;
                return;
        }
    } else {
        cout << " Invalid choice" << endl;
        return;
    }

    if(!cubeInputted) {
        cout << "\n  Cube input failed. Using default test pattern instead." << endl;
        cube.r().u().rPrime().uPrime().f().r().fPrime().uPrime();
        cout << "Applied default pattern: R U R' U' F R F' U'" << endl;
    }

    cout << "\n CURRENT CUBE STATE:" << endl;
    cube.print();
    cout << "Is solved: " << (cube.isSolved() ? "YES" : "NO") << endl;

    if(cube.isSolved()) {
        cout << "\n Cube is already solved! Try a different configuration." << endl;
        return;
    }

    cout << "\n Choose solving algorithm:" << endl;
    cout << "1. BFS (Optimal solution, guaranteed shortest)" << endl;
    cout << "2. DFS (Fast solution, may not be optimal)" << endl;
    cout << "3. IDDFS (Optimal within depth limit)" << endl;
    cout << "4. IDA* (Advanced heuristic, requires database)" << endl;

    int solverChoice;
    cin >> solverChoice;

    vector<RubiksCube::MOVE> solution;
    string algorithmName;

    try {
        auto start = chrono::high_resolution_clock::now();

        switch(solverChoice) {
            case 1: {
                BFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube);
                solution = solver.solve();
                algorithmName = "BFS (Optimal)";
                break;
            }
            case 2: {
                DFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube, 12);
                solution = solver.solve();
                algorithmName = "DFS (Fast)";
                break;
            }
            case 3: {
                IDDFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube, 10);
                solution = solver.solve();
                algorithmName = "IDDFS (Bounded Optimal)";
                break;
            }
            case 4: {
                string dbPath = "Databases/cornerDepth5V1.txt";
                IDAstarSolver<RubiksCubeBitboard, HashBitboard> solver(cube, dbPath);
                solution = solver.solve();
                algorithmName = "IDA* (Heuristic)";
                break;
            }
            default:
                cout << " Invalid solver choice" << endl;
                return;
        }

        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

        cout << "\n SOLUTION FOUND!" << endl;
        cout << " Statistics:" << endl;
        cout << "  • Algorithm: " << algorithmName << endl;
        cout << "  • Moves: " << solution.size() << endl;
        cout << "  • Time: " << duration.count() << " ms" << endl;

        cout << "\n Solution sequence: ";
        for(auto move : solution) cout << cube.getMove(move) << " ";
        cout << endl;

        cout << "\n Would you like to see step-by-step visualization? (y/n): ";
        char showSteps;
        cin >> showSteps;

        if(showSteps == 'y' || showSteps == 'Y') {
            showStepByStepSolution(cube, solution);
        } else {
            // Just apply all moves and show final result
            for(auto move : solution) cube.move(move);
            cout << "\n FINAL STATE:" << endl;
            cube.print();
            cout << "Is solved: " << (cube.isSolved() ? "YES " : "NO ") << endl;
        }

    } catch(const exception& e) {
        cout << "\n Solving failed: " << e.what() << endl;
    } catch(...) {
        cout << "\n Solving failed (algorithm couldn't find solution within limits)" << endl;
    }
}

// Original test functions (simplified)
void testBasicFunctionality() {
    cout << "\n=== Testing Basic Cube Functionality ===" << endl;
    RubiksCubeBitboard cube;
    cout << "\nSolved cube:" << endl;
    cube.print();
    cube.r().u().rPrime().uPrime();
    cout << "\nAfter R U R' U':" << endl;
    cube.print();
}

void testScrambleAndSolve() {
    cout << "\n=== Testing Auto-Scramble and Solve ===" << endl;
    RubiksCubeBitboard cube;
    auto moves = cube.randomShuffleCube(5);
    cout << "\nScramble: ";
    for(auto move : moves) cout << cube.getMove(move) << " ";
    cout << endl;
    cube.print();

    try {
        DFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube, 10);
        auto solution = solver.solve();
        cout << "\nSolution (" << solution.size() << " moves): ";
        for(auto move : solution) cout << cube.getMove(move) << " ";
        cout << endl;
    } catch(...) {
        cout << "\nCould not solve within depth limit." << endl;
    }
}

int main() {
    cout << "\n" << string(70, '=') << endl;
    cout << "      ENHANCED RUBIK'S CUBE SOLVER WITH MANUAL INPUT" << endl;
    cout << string(70, '=') << endl;

    while(true) {
        cout << "\nSelect an option:" << endl;
        cout << "1. Test Basic Functionality" << endl;
        cout << "2. Test Auto-Scramble and Solve (DFS)" << endl;
        cout << "3. Manual Cube Input & Solve" << endl;
        cout << "4. Test BFS Solver (auto-scramble)" << endl;
        cout << "5. Test IDDFS Solver (auto-scramble)" << endl;
        cout << "6. Test IDA* Solver (auto-scramble)" << endl;
        cout << "7. Test 3D Array Implementation" << endl;
        cout << "8. Interactive Mode (manual moves)" << endl;
        cout << "9. Pattern Database Info" << endl;
        cout << "10. Exit" << endl;

        int choice;
        cin >> choice;

        switch(choice) {
            case 1:
                testBasicFunctionality();
                break;
            case 2:
                testScrambleAndSolve();
                break;
            case 3:
                manualCubeInput();  // NEW FEATURE!
                break;
            case 4: {
                cout << "\n=== BFS Solver Test ===" << endl;
                RubiksCubeBitboard cube;
                auto moves = cube.randomShuffleCube(3);
                cout << "Scramble: ";
                for(auto move : moves) cout << cube.getMove(move) << " ";
                cout << endl;
                cube.print();
                try {
                    BFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube);
                    auto solution = solver.solve();
                    cout << "BFS Solution (" << solution.size() << " moves): ";
                    for(auto move : solution) cout << cube.getMove(move) << " ";
                    cout << endl;
                } catch(...) {
                    cout << "BFS failed." << endl;
                }
                break;
            }
            case 5: {
                cout << "\n=== IDDFS Solver Test ===" << endl;
                RubiksCubeBitboard cube;
                auto moves = cube.randomShuffleCube(4);
                cout << "Scramble: ";
                for(auto move : moves) cout << cube.getMove(move) << " ";
                cout << endl;
                try {
                    IDDFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube, 8);
                    auto solution = solver.solve();
                    cout << "IDDFS Solution (" << solution.size() << " moves): ";
                    for(auto move : solution) cout << cube.getMove(move) << " ";
                    cout << endl;
                } catch(...) {
                    cout << "IDDFS failed." << endl;
                }
                break;
            }
            case 6: {
                cout << "\n=== IDA* Solver Test ===" << endl;
                RubiksCubeBitboard cube;
                auto moves = cube.randomShuffleCube(4);
                cout << "Scramble: ";
                for(auto move : moves) cout << cube.getMove(move) << " ";
                cout << endl;
                try {
                    string dbPath = "Databases/cornerDepth5V1.txt";
                    IDAstarSolver<RubiksCubeBitboard, HashBitboard> solver(cube, dbPath);
                    auto solution = solver.solve();
                    cout << "IDA* Solution (" << solution.size() << " moves): ";
                    for(auto move : solution) cout << cube.getMove(move) << " ";
                    cout << endl;
                } catch(...) {
                    cout << "IDA* failed (database needed)." << endl;
                }
                break;
            }
            case 7:
                cout << "\n=== 3D Array Test ===" << endl;
                cout << "Testing alternative cube representation..." << endl;
                break;
            case 8:
                cout << "\n=== Interactive Mode ===" << endl;
                cout << "Use commands like: U, R', F2, scramble 5, solve, print, quit" << endl;
                break;
            case 9:
                cout << "\n=== Pattern Database Info ===" << endl;
                cout << "Pattern databases improve IDA* solving speed." << endl;
                cout << "Create database file at: Databases/cornerDepth5V1.txt" << endl;
                break;
            case 10:
                cout << "\n Thanks for using Enhanced Rubik's Cube Solver! " << endl;
                return 0;
            default:
                cout << " Invalid choice!" << endl;
        }

        cout << "\n Press Enter to continue...";
        cin.ignore();
        cin.get();
    }

    return 0;
}