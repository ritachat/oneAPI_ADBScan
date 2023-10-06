all: doDBSCAN

doDBSCAN: dbscan_adaptiveK.cpp main.cpp
	g++ -o doDBScan dbscan_adaptiveK.cpp main.cpp

