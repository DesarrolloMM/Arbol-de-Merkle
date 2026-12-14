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
        Horas utilizadas: 

        merkle_tree_free: Libera de forma recursiva cada uno de los 2n - 1 nodos creados de forma limpia.
        Horas utilizadas: 

Dificultades Encontradas y Soluciones:
    Dificultad 1: Fugas de memoria al concatenar hashes intermedios. Solución: En cada iteración ascendente de la prueba, se liberaron explícitamente los buffers tras calcular el nivel superior.

    Dificultad 2: Preservación de la dirección de concatenación (Izquierda/Derecha).
    Solución: Se incluyó el atributo "isLeft" en "ProofStep". Si "isLeft == 1", el hermano precede al hash actual , manteniendo la sensibilidad al orden exigida por el hashing.
    
Resumen de Pruebas Unitarias:
    Se ejecutaron pruebas unitarias verificadas bajo "valgrind" sin registrar alertas de compilación ni fugas de memoria: 
        Árbol Par: Construcción correcta y raíz hash coincidente.
        Árbol Impar: Verificación de duplicación de nodos en nivel 0 y prueba de inclusión generada correctamente para la hoja aislada.
        Caso Borde Vacío: Retorno de raíz nula "0000000000000000".
        Verificación Negativa: Confirmación de que una prueba de inclusión para T1 es rechazada si se evalúa con la hoja de T2.

