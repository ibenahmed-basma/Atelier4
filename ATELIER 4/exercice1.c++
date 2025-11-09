#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ========================
// Classe Client
// ========================
class Client {
private:
    string nom;
    string CIN;
    int idClient;

public:
    Client(string n, string c, int id)
        : nom(n), CIN(c), idClient(id) {}

    void afficherInfos() const {
        cout << "Nom : " << nom << " | CIN : " << CIN
             << " | ID Client : " << idClient << endl;
    }

    // Déclaration d'amitié
    friend class CompteBancaire;
    friend class Banque;
};

// ========================
// Classe CompteBancaire
// ========================
class CompteBancaire {
private:
    int numeroCompte;
    double solde;
    string codeSecret;
    Client* proprietaire;

public:
    CompteBancaire(int num, double s, string code, Client* client)
        : numeroCompte(num), solde(s), codeSecret(code), proprietaire(client) {}

    void deposer(double montant) {
        solde += montant;
        cout << "Dépôt de " << montant << " DH effectué sur le compte "
             << numeroCompte << endl;
    }

    bool retirer(double montant) {
        if (montant > solde) {
            cout << "Solde insuffisant !" << endl;
            return false;
        }
        solde -= montant;
        cout << "Retrait de " << montant << " DH effectué sur le compte "
             << numeroCompte << endl;
        return true;
    }

    // Déclarations d'amitié
    friend class AgentBancaire;
    friend class Banque;
};

// ========================
// Classe AgentBancaire
// ========================
class AgentBancaire {
private:
    string nomAgent;
    int codeAgent;

public:
    AgentBancaire(string nom, int code)
        : nomAgent(nom), codeAgent(code) {}

    void consulterCodeSecret(const CompteBancaire& c) const {
        cout << "Agent " << nomAgent
             << " consulte le code secret du compte "
             << c.numeroCompte << " : " << c.codeSecret << endl;
    }

    void transferer(CompteBancaire& source, CompteBancaire& destination, double montant) const {
        if (source.retirer(montant)) {
            destination.deposer(montant);
            cout << "Transfert de " << montant
                 << " DH de " << source.numeroCompte
                 << " vers " << destination.numeroCompte << " effectué." << endl;
        }
    }
};

// ========================
// Classe Banque
// ========================
class Banque {
private:
    string nomBanque;
    vector<Client*> clients;
    vector<CompteBancaire*> comptes;

public:
    Banque(string nom) : nomBanque(nom) {}

    void ajouterClient(Client* c) {
        clients.push_back(c);
    }

    void ajouterCompte(CompteBancaire* cb) {
        comptes.push_back(cb);
    }

    void afficherAudit() const {
        cout << "\n===== RAPPORT D’AUDIT DE LA BANQUE : " << nomBanque << " =====" << endl;
        for (auto c : comptes) {
            cout << "Compte N°" << c->numeroCompte
                 << " | Solde : " << c->solde << " DH"
                 << " | Code secret : " << c->codeSecret
                 << " | Client : " << c->proprietaire->CIN << endl;
        }
        cout << "===============================================================" << endl;
    }

    void afficherClients() const {
        cout << "\nListe des clients :" << endl;
        for (auto cl : clients)
            cl->afficherInfos();
    }

    void afficherComptes() const {
        cout << "\nListe des comptes :" << endl;
        for (auto cb : comptes)
            cout << "Compte " << cb->numeroCompte
                 << " - Solde : " << cb->solde << " DH" << endl;
    }
};

// ========================
// Fonction main
// ========================
int main() {
    // Création de la banque
    Banque b("Banque Nationale");

    // Création des clients
    Client c1("Basma", "AA12345", 1);
    Client c2("Youssef", "BB67890", 2);

    // Ajout à la banque
    b.ajouterClient(&c1);
    b.ajouterClient(&c2);

    // Création des comptes
    CompteBancaire compte1(1001, 5000, "abc123", &c1);
    CompteBancaire compte2(1002, 3000, "xyz789", &c2);

    b.ajouterCompte(&compte1);
    b.ajouterCompte(&compte2);

    // Création d’un agent
    AgentBancaire agent("Omar", 777);

    // Opérations
    compte1.deposer(1500);
    compte2.retirer(500);
    agent.transferer(compte1, compte2, 1000);

    // Consultation confidentielle
    agent.consulterCodeSecret(compte2);

    // Affichage général
    b.afficherClients();
    b.afficherComptes();

    // Rapport d’audit interne (accès aux données sensibles)
    b.afficherAudit();

    return 0;
}
