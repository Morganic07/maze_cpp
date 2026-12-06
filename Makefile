CXX = g++

OBJETS = agent.o maze.o main.o 


maze: $(OBJETS)
	$(CXX) $(OBJETS) -o $@ 



main.o: main.cpp maze.h agent.h
	$(CXX) -c main.cpp

maze.o: maze.cpp maze.h
	$(CXX) -c maze.cpp

agent.o: agent.cpp agent.h maze.h
	$(CXX) -c agent.cpp

clean:
	rm -f $(OBJETS) maze