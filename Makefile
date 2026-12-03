# Regla para el test de TableEntry
bin/testTableEntry: testTableEntry.cpp TableEntry.h
	mkdir -p bin
	g++ -o bin/testTableEntry testTableEntry.cpp

# Regla para el test de HashTable
bin/testHashTable: testHashTable.cpp HashTable.h Dict.h TableEntry.h
	mkdir -p bin
	g++ -o bin/testHashTable testHashTable.cpp

# Elimina los ficheros generados
clean:
	rm -rf *.o *.gch *.pch bin 
