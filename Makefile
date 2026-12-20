CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic
CIBLE = gestion_parc
SOURCES = Equipement.cpp PosteTravail.cpp Serveur.cpp EquipementReseau.cpp ParcInformatique.cpp main.cpp
OBJETS = $(SOURCES:.cpp=.o)

.PHONY: all test clean
all: $(CIBLE)

$(CIBLE): $(OBJETS)
	$(CXX) $(CXXFLAGS) $(OBJETS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

test: $(CIBLE)
	./$(CIBLE)

clean:
	$(RM) $(CIBLE) $(OBJETS) $(OBJETS:.o=.d)

-include $(OBJETS:.o=.d)
