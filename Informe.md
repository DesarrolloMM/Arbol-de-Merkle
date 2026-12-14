Declaración de uso de IA:
Se utilizo IA para la generación de código de ejemplo, corrección de errores,
sugerencias de funciones auxiliares, explicaciones de algoritmos para la construcción del 
arbol de Merkle, ejecución de pruebas y verificación de fugas de memoria.


Integrantes: Matias Maranzana y David Dominguez

Responsabilidades:
    Matias Maranzana: Modelo de datos y contrucción 
    David Dominguez: Verificación y memoria.

Desiciones de diseño:
    Representación por niveles (MerkleNode***): El arbol almacena una matrpiz dinámica por nivel (levels contiene las hojas y levels[height] la raíz).
    La función merkleTreeProof accede de forma directa al nodo hermano en cualquier nivel.

    Manejo de nodos duplicados (casos impares): Cuando un nivel contiene nodos impares, se duplica el último nodo para evitar la liberación doble de memoria.

    Copia de hashes: merkleTreeRoot y merkleTreeProof retornan copias independientes (implementación de malloc) de los datos requeridos. Otorga la responsabilidad de liberación al llamador y previene la corrupción o liberación accidental de la memoria interna del arbol

    Resonsabilidad de funciones y complejidad temporal:
        createMerkleTree: Para n hojas, el árbol binario contiene un total de 2n - 1 nodos. Construir el árbol nivel por nivel procesa cada nodo exactamente una vez.
        Horas utilizadas: 7
    
        merkleTreeRoot: Acceso directo al hash de la raíz almacenado en tree->root y copia de memoria de 17 bytes.
        Horas utilizadas 2

        merkleTreeProof:El número de pasos registrados en la prueba equivale exactamente a la altura del árbol.
        Horas utilizadas: 5

        verify_proof:Procesa secuencialmente los h pasos de la prueba recalculando el hash concatenado en cada nivel.
        Horas utilizadas

        merkle_tree_free: Libera de forma recursiva cada uno de los 2n - 1 nodos creados de forma limpia.
        Horas utilizadas



