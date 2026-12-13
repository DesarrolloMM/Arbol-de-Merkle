#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include"merkle.h"

static void printTestResult(const char* testName, bool passed){
    printf("[%s] %s\n", passed ? "PASS": "FAIL", testName);
}

int main(){
    /*
    @brief Arbol par
    */
    char* dataEven[] = {"T1","T2","T3","T4"};
    MerkleTree* treeEven = createMerkleTree(dataEven, 4);
    bool testOneValid = (treeEven != NULL) && (treeEven->num_leaves == 4) && (treeEven->root != NULL);
    printTestResult("Test 1: Creación del arbol par, 4 elementos", testOneValid);

    char * rootEven = merkleTreeRoot(treeEven);
    bool testOneRoot = (rootEven != NULL) && (strlen(rootEven) == 16);
    printTestResult("Obtener raíz válida", testOneRoot);
    free(rootEven);

    /*
    @brief Arbol impar
    */

    char* dataOdd[] = {"T1", "T2", "T3"};
    MerkleTree * treeOdd = createMerkleTree(dataOdd, 3);
    bool testTwoValid = (treeOdd != NULL) && (treeOdd->num_leaves == 3);
    printTestResult("Test 2: Creacíon del arbol impar, 3 elementos", testTwoValid);

    /*
    @brief La hoja en índice 2 no tiene hermano derecho, se debe retornal la copia 
    */
    MerkleProof* proofOdd = merkleTreeProof(treeOdd, 2);
    bool testTwoProof = (proofOdd != NULL) && (proofOdd->length == treeOdd->height);
    printTestResult("Generación de prueba de Merkle para nodo duplicado", testTwoProof);
    merkle_proof_free(proofOdd);

    /*
    @brief Caso borde, lista vacía
    */

    MerkleTree * treeEmpty = createMerkleTree(NULL, 0);
    char* rootEmpty =  merkleTreeRoot(treeEmpty);

    bool testThreeValid = (treeEmpty != NULL) && (rootEmpty != NULL) && (strcmp(rootEmpty, "0000000000000000") == 0);
    printTestResult("Caso borde: lista vacía", testThreeValid);
    free(treeEmpty);

    MerkleTree * treeInvalid = createMerkleTree(NULL, 5);
    bool testFourValid = (treeInvalid == NULL);
    printTestResult("Caso borde: entrada inválida", testFourValid);

    MerkleProof * proofOutOfBounds = merkleTreeProof(treeEven, 10);
    bool testFourdOdd = (proofOutOfBounds == NULL);
    printTestResult("Retorno NULL para índice fuera de rango", testFourdOdd);

    merkle_tree_free(treeEven);
    merkle_tree_free(treeOdd);
    merkle_tree_free(treeEmpty);

    return 0;
}

