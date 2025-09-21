//
// Created by Lakshya Mittal on 17-12-2021.
// FINAL CORRECTED VERSION - Proper constructor parameters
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

void testBasicFunctionality() {
    cout << "\n=== Testing Basic Cube Functionality ===" << endl;

    RubiksCubeBitboard cube;

    cout << "\nSolved cube:" << endl;
    cube.print();
    cout << "Is solved: " << (cube.isSolved() ? "YES" : "NO") << endl;

    cout << "\nApplying moves: R U R' U'" << endl;
    cube.r().u().rPrime().uPrime();

    cube.print();
    cout << "Is solved: " << (cube.isSolved() ? "YES" : "NO") << endl;

    cout << "\nApplying reverse moves: U R U' R'" << endl;
    cube.u().r().uPrime().rPrime();

    cube.print();
    cout << "Is solved: " << (cube.isSolved() ? "YES" : "NO") << endl;
}

void testScrambleAndSolve() {
    cout << "\n=== Testing Scramble and Solve ===" << endl;

    RubiksCubeBitboard cube;

    cout << "\nScrambling with 5 random moves..." << endl;
    auto moves = cube.randomShuffleCube(5);

    cout << "Scramble moves: ";
    for(auto move : moves) {
        cout << cube.getMove(move) << " ";
    }
    cout << endl;

    cout << "\nScrambled cube:" << endl;
    cube.print();

    if(cube.isSolved()) {
        cout << "Lucky! Still solved after scramble." << endl;
        return;
    }

    // Try to solve with DFS
    try {
        cout << "\nAttempting to solve with DFS (depth limit 8)..." << endl;

        DFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube, 8);

        auto start = chrono::high_resolution_clock::now();
        auto solution = solver.solve();
        auto end = chrono::high_resolution_clock::now();

        auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

        cout << "\n✅ Solution found!" << endl;
        cout << "Moves: " << solution.size() << endl;
        cout << "Time: " << duration.count() << " ms" << endl;
        cout << "Solution: ";

        for(auto move : solution) {
            cout << cube.getMove(move) << " ";
        }
        cout << endl;

        // Apply solution to verify
        for(auto move : solution) {
            cube.move(move);
        }

        cout << "\nCube after applying solution:" << endl;
        cube.print();
        cout << "Is solved: " << (cube.isSolved() ? "YES ✅" : "NO ❌") << endl;

    } catch(const exception& e) {
        cout << "\n❌ Could not solve: " << e.what() << endl;
    } catch(...) {
        cout << "\n❌ Could not solve within depth limit." << endl;
    }
}

void testBFS() {
    cout << "\n=== Testing BFS Solver ===" << endl;

    RubiksCubeBitboard cube;

    cout << "\nApplying simple scramble: R U" << endl;
    cube.r().u();

    cube.print();

    try {
        cout << "\nSolving with BFS (guaranteed optimal)..." << endl;

        BFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube);

        auto start = chrono::high_resolution_clock::now();
        auto solution = solver.solve();
        auto end = chrono::high_resolution_clock::now();

        auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

        cout << "\n✅ BFS Solution found!" << endl;
        cout << "Moves: " << solution.size() << " (optimal)" << endl;
        cout << "Time: " << duration.count() << " ms" << endl;
        cout << "Solution: ";

        for(auto move : solution) {
            cout << cube.getMove(move) << " ";
        }
        cout << endl;

    } catch(...) {
        cout << "\n❌ BFS failed or took too long." << endl;
    }
}

void testIDAstar() {
    cout << "\n=== Testing IDA* Solver ===" << endl;

    RubiksCubeBitboard cube;

    cout << "\nScrambling with 4 moves..." << endl;
    auto scramble = cube.randomShuffleCube(4);

    cout << "Scramble: ";
    for(auto move : scramble) cout << cube.getMove(move) << " ";
    cout << endl;

    cube.print();

    try {
        cout << "\nAttempting to solve with IDA* (requires pattern database)..." << endl;

        // IDAstarSolver requires (cube, database_filename)
        string dbPath = "Databases/cornerDepth5V1.txt";

        IDAstarSolver<RubiksCubeBitboard, HashBitboard> solver(cube, dbPath);

        auto start = chrono::high_resolution_clock::now();
        auto solution = solver.solve();
        auto end = chrono::high_resolution_clock::now();

        auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

        cout << "\n✅ IDA* Solution found!" << endl;
        cout << "Moves: " << solution.size() << endl;
        cout << "Time: " << duration.count() << " ms" << endl;
        cout << "Solution: ";

        for(auto move : solution) {
            cout << cube.getMove(move) << " ";
        }
        cout << endl;

    } catch(const exception& e) {
        cout << "\n❌ IDA* failed: " << e.what() << endl;
        cout << "Note: IDA* requires a pattern database file at: Databases/cornerDepth5V1.txt" << endl;
    } catch(...) {
        cout << "\n❌ IDA* failed - likely missing pattern database file." << endl;
        cout << "Note: Create the database using option 5 in main menu first." << endl;
    }
}

void testIDDFS() {
    cout << "\n=== Testing IDDFS Solver ===" << endl;

    RubiksCubeBitboard cube;

    cout << "\nApplying simple scramble: R U R'" << endl;
    cube.r().u().rPrime();
    cube.print();

    try {
        cout << "\nSolving with IDDFS (depth limit 6)..." << endl;

        IDDFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube, 6);

        auto start = chrono::high_resolution_clock::now();
        auto solution = solver.solve();
        auto end = chrono::high_resolution_clock::now();

        auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

        cout << "\n✅ IDDFS Solution found!" << endl;
        cout << "Moves: " << solution.size() << endl;
        cout << "Time: " << duration.count() << " ms" << endl;
        cout << "Solution: ";

        for(auto move : solution) {
            cout << cube.getMove(move) << " ";
        }
        cout << endl;

    } catch(...) {
        cout << "\n❌ IDDFS failed within depth limit." << endl;
    }
}

void test3dArray() {
    cout << "\n=== Testing 3D Array Implementation ===" << endl;

    RubiksCube3dArray cube;

    cout << "\nApplying moves: R U" << endl;
    cube.r().u();
    cube.print();

    try {
        cout << "\nSolving with DFS using 3D Array..." << endl;

        DFSSolver<RubiksCube3dArray, Hash3d> solver(cube, 6);

        auto solution = solver.solve();

        cout << "\n✅ 3D Array Solution found!" << endl;
        cout << "Moves: " << solution.size() << endl;
        cout << "Solution: ";

        for(auto move : solution) {
            cout << cube.getMove(move) << " ";
        }
        cout << endl;

    } catch(...) {
        cout << "\n❌ 3D Array solver failed." << endl;
    }
}

void interactiveMode() {
    cout << "\n=== Interactive Mode ===" << endl;

    RubiksCubeBitboard cube;

    cout << "\nCommands:" << endl;
    cout << "  print - Show current cube" << endl;
    cout << "  reset - Reset to solved" << endl;
    cout << "  scramble <n> - Apply n random moves" << endl;
    cout << "  solve - Solve current state with DFS" << endl;
    cout << "  bfs - Solve with BFS (optimal)" << endl;
    cout << "  <move> - Apply move (U, R, F, L, B, D, U', R', etc.)" << endl;
    cout << "  quit - Exit" << endl;

    string command;
    while(true) {
        cout << "\n> ";
        cin >> command;

        if(command == "quit" || command == "q") {
            break;
        }
        else if(command == "print") {
            cube.print();
            cout << "Solved: " << (cube.isSolved() ? "YES" : "NO") << endl;
        }
        else if(command == "reset") {
            cube = RubiksCubeBitboard();
            cout << "Reset to solved state." << endl;
        }
        else if(command == "scramble") {
            int n;
            cin >> n;
            if(n > 0 && n <= 20) {
                auto moves = cube.randomShuffleCube(n);
                cout << "Applied " << n << " moves: ";
                for(auto move : moves) cout << cube.getMove(move) << " ";
                cout << endl;
            } else {
                cout << "Please enter a number between 1 and 20." << endl;
            }
        }
        else if(command == "solve") {
            if(cube.isSolved()) {
                cout << "Already solved!" << endl;
            } else {
                try {
                    cout << "Solving with DFS..." << endl;
                    DFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube, 10);
                    auto solution = solver.solve();

                    cout << "Solution (" << solution.size() << " moves): ";
                    for(auto move : solution) cout << cube.getMove(move) << " ";
                    cout << endl;

                    // Apply solution
                    for(auto move : solution) cube.move(move);
                    cout << "Solution applied!" << endl;

                } catch(...) {
                    cout << "Could not solve (try smaller scramble)." << endl;
                }
            }
        }
        else if(command == "bfs") {
            if(cube.isSolved()) {
                cout << "Already solved!" << endl;
            } else {
                try {
                    cout << "Solving with BFS (optimal)..." << endl;
                    BFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube);
                    auto solution = solver.solve();

                    cout << "Optimal solution (" << solution.size() << " moves): ";
                    for(auto move : solution) cout << cube.getMove(move) << " ";
                    cout << endl;

                    // Apply solution
                    for(auto move : solution) cube.move(move);
                    cout << "Solution applied!" << endl;

                } catch(...) {
                    cout << "BFS failed (cube too scrambled)." << endl;
                }
            }
        }
        else {
            // Try to parse as a move
            bool validMove = true;
            try {
                if(command == "U") cube.u();
                else if(command == "U'" || command == "u'") cube.uPrime();
                else if(command == "U2") cube.u2();
                else if(command == "R") cube.r();
                else if(command == "R'" || command == "r'") cube.rPrime();
                else if(command == "R2") cube.r2();
                else if(command == "F") cube.f();
                else if(command == "F'" || command == "f'") cube.fPrime();
                else if(command == "F2") cube.f2();
                else if(command == "L") cube.l();
                else if(command == "L'" || command == "l'") cube.lPrime();
                else if(command == "L2") cube.l2();
                else if(command == "B") cube.b();
                else if(command == "B'" || command == "b'") cube.bPrime();
                else if(command == "B2") cube.b2();
                else if(command == "D") cube.d();
                else if(command == "D'" || command == "d'") cube.dPrime();
                else if(command == "D2") cube.d2();
                else {
                    validMove = false;
                }

                if(validMove) {
                    cout << "Applied: " << command << endl;
                    if(cube.isSolved()) {
                        cout << "🎉 SOLVED! 🎉" << endl;
                    }
                } else {
                    cout << "Unknown command: " << command << endl;
                }

            } catch(...) {
                cout << "Error applying move." << endl;
            }
        }
    }
}

void createPatternDatabase() {
    cout << "\n=== Pattern Database Creation ===" << endl;
    cout << "\nThis would create a corner pattern database file." << endl;
    cout << "Warning: This process takes a very long time (hours)!" << endl;
    cout << "\nFor now, you can use other solvers (DFS, BFS, IDDFS) that don't require databases." << endl;
    cout << "\nTo use IDA*, you would need to:" << endl;
    cout << "1. Create a 'Databases' folder in your project" << endl;
    cout << "2. Run a pattern database generation program" << endl;
    cout << "3. Place the generated file at: Databases/cornerDepth5V1.txt" << endl;
}

int main() {
    cout << "\n" << string(60, '=') << endl;
    cout << "      RUBIK'S CUBE SOLVER - FINAL WORKING VERSION" << endl;
    cout << string(60, '=') << endl;

    while(true) {
        cout << "\nSelect an option:" << endl;
        cout << "1. Test Basic Functionality" << endl;
        cout << "2. Test Scramble and Solve (DFS)" << endl;
        cout << "3. Test BFS Solver" << endl;
        cout << "4. Test IDDFS Solver" << endl;
        cout << "5. Test IDA* Solver (requires database)" << endl;
        cout << "6. Test 3D Array Implementation" << endl;
        cout << "7. Interactive Mode" << endl;
        cout << "8. Pattern Database Info" << endl;
        cout << "9. Exit" << endl;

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
                testBFS();
                break;
            case 4:
                testIDDFS();
                break;
            case 5:
                testIDAstar();
                break;
            case 6:
                test3dArray();
                break;
            case 7:
                interactiveMode();
                break;
            case 8:
                createPatternDatabase();
                break;
            case 9:
                cout << "\nThanks for using Rubik's Cube Solver! 🧩" << endl;
                return 0;
            default:
                cout << "Invalid choice, please try again." << endl;
        }

        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    }

    return 0;
}