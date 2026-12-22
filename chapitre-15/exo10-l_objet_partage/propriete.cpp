// L'hote qui arbitre la propriete d'un objet : les messages sont traites
// dans l'ordre d'arrivee chez l'hote (t + latence), de facon stable.
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Message {
    long long envoi;
    long long id;
    std::string action;
    long long latence;
    long long arrivee;
};

int main() {
    int n = 0;
    std::cin >> n;
    std::vector<Message> messages;
    for (int i = 0; i < n; ++i) {
        Message m;
        std::cin >> m.envoi >> m.id >> m.action >> m.latence;
        m.arrivee = m.envoi + m.latence;
        messages.push_back(m);
    }

    // Tri stable : a arrivee egale, l'ordre de l'entree est conserve.
    std::stable_sort(messages.begin(), messages.end(),
                     [](const Message &a, const Message &b) { return a.arrivee < b.arrivee; });

    long long proprietaire = 0; // 0 : l'objet est libre
    int accordes = 0, refuses = 0, ignores = 0;

    for (const Message &m : messages) {
        std::string resultat;
        if (m.action == "PRENDRE") {
            if (proprietaire == 0) {
                proprietaire = m.id;
                resultat = "ACCORDE";
                ++accordes;
            } else {
                resultat = "REFUSE";
                ++refuses;
            }
        } else {
            if (proprietaire == m.id) {
                proprietaire = 0;
                resultat = "RENDU";
            } else {
                resultat = "IGNORE";
                ++ignores;
            }
        }
        std::cout << m.arrivee << " " << m.id << " " << m.action << " " << resultat << "\n";
    }

    std::cout << "ACCORDES " << accordes << " REFUSES " << refuses << " IGNORES " << ignores << "\n";
    std::cout << "PROPRIETAIRE " << proprietaire << "\n";
    return 0;
}
