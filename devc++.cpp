#include <iostream>
#include <string>
#include <iomanip>
#include <algorithm>
#include <vector>

using namespace std;

// =============================================
// STRUCTURES DE DONNEES
// =============================================

// Structure pour un client
struct Client {
    string idcl;
    string nom;
    string filiere;
    string niveau;
};

// Structure pour une facture
struct Facture {
    int idfact;
    double montant;
    string objet;
    string idcl;
};

// Constantes
const int N = 3;  // Nombre de lignes dans la matrice
const int M = 4;  // Nombre de colonnes dans la matrice
const int P = 8;  // Nombre maximum de clients

// Variables globales
Facture matriceFactures[N][M] = {0};  // Matrice 3x4 de factures
Client tableauClients[P];             // Tableau de 8 clients
int nbClients = 0;                    // Nombre réel de clients
int nbFactures = 0;                   // Nombre réel de factures

// =============================================
// FONCTIONS (SOUS-PROGRAMMES)
// =============================================

// 1. Remplir la matrice des factures
void RemplirFact() {
    cout << "\n=== REMPLISSAGE DES FACTURES ===\n";
    
    // Initialisation avec les données de l'énoncé
    Facture facturesInit[] = {
        {1, 150000, "inscription", "Cl002"},
        {2, 200000, "mensualite", "Cl002"},
        {3, 250000, "inscription", "Cl001"},
        {4, 600000, "Mensualite", "Cl001"},
        {5, 150000, "Tenue", "Cl002"},
        {6, 250000, "Inscription", "Cl003"},
        {7, 100000, "Tenue", "Cl003"},
        {8, 800000, "Mensualite", "Cl003"},
        {9, 700000, "Mensualite", "Cl002"},
        {10, 200000, "Tenue", "Cl004"},
        {11, 400000, "Inscription", "Cl005"},
        {12, 100000, "inscription", "Cl006"}
    };
    
    int nbFacts = sizeof(facturesInit) / sizeof(Facture);
    nbFactures = (nbFacts < N * M) ? nbFacts : N * M;
    
    // Remplir la matrice
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            int index = i * M + j;
            if (index < nbFactures) {
                matriceFactures[i][j] = facturesInit[index];
            }
        }
    }
    
    cout << nbFactures << " factures ont ete initialisees.\n";
}

// 2. Remplir le tableau des clients
void RemplirClient() {
    cout << "\n=== REMPLISSAGE DES CLIENTS ===\n";
    
    Client clientsInit[] = {
        {"Cl001", "Moussa sow", "IR", "M2"},
        {"Cl002", "Jean diouf", "IR", "M2"},
        {"Cl003", "Djibril fall", "IR", "M1"},
        {"Cl004", "Omar seck", "IR", "M2"},
        {"Cl005", "Awa ly", "IR", "M2"},
        {"Cl006", "Maimouna fall", "IR", "M1"},
        {"Cl007", "Oumy dieng", "IR", "M2"},
        {"Cl008", "Maty mbaye", "IR", "M2"}
    };
    
    nbClients = P;
    for (int i = 0; i < P; i++) {
        tableauClients[i] = clientsInit[i];
    }
    
    cout << nbClients << " clients ont ete initialises.\n";
}

// 3. Nombre de clients
int NombreClient() {
    return nbClients;
}

// 4. Total des inscriptions (tous clients confondus)
double TotalInscription() {
    double total = 0;
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (matriceFactures[i][j].objet == "inscription" || 
                matriceFactures[i][j].objet == "Inscription") {
                total += matriceFactures[i][j].montant;
            }
        }
    }
    
    return total;
}

// 5. Total des inscriptions par filière
double TotalInscriptionParFiliere(const string& filiere) {
    double total = 0;
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            Facture& fact = matriceFactures[i][j];
            
            // Vérifier si c'est une inscription
            if (fact.objet == "inscription" || fact.objet == "Inscription") {
                // Trouver le client correspondant
                for (int k = 0; k < nbClients; k++) {
                    if (tableauClients[k].idcl == fact.idcl && 
                        tableauClients[k].filiere == filiere) {
                        total += fact.montant;
                        break;
                    }
                }
            }
        }
    }
    
    return total;
}

// 6. Moyenne des mensualités
double MoyenneMensualite() {
    double somme = 0;
    int compte = 0;
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (matriceFactures[i][j].objet == "mensualite" || 
                matriceFactures[i][j].objet == "Mensualite") {
                somme += matriceFactures[i][j].montant;
                compte++;
            }
        }
    }
    
    return (compte > 0) ? (somme / compte) : 0;
}

// 7. Total des paiements pour un client spécifique
double TotalPaiementClient(const string& idcl) {
    double total = 0;
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (matriceFactures[i][j].idcl == idcl) {
                total += matriceFactures[i][j].montant;
            }
        }
    }
    
    return total;
}

// 8. Total des paiements par niveau
double TotalPaiementNiveau(const string& niveau) {
    double total = 0;
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            Facture& fact = matriceFactures[i][j];
            
            // Trouver le client correspondant
            for (int k = 0; k < nbClients; k++) {
                if (tableauClients[k].idcl == fact.idcl && 
                    tableauClients[k].niveau == niveau) {
                    total += fact.montant;
                    break;
                }
            }
        }
    }
    
    return total;
}

// 9. Liste des paiements d'un étudiant par nom
void ListePaiementParNom(const string& nom) {
    cout << "\n=== LISTE DES PAIEMENTS POUR " << nom << " ===\n";
    
    // Trouver l'ID du client
    string idClient = "";
    for (int i = 0; i < nbClients; i++) {
        if (tableauClients[i].nom == nom) {
            idClient = tableauClients[i].idcl;
            break;
        }
    }
    
    if (idClient.empty()) {
        cout << "Client non trouve.\n";
        return;
    }
    
    cout << left << setw(10) << "ID Fact" 
         << setw(15) << "Montant" 
         << setw(20) << "Objet" 
         << setw(10) << "ID Client" << endl;
    cout << string(55, '-') << endl;
    
    bool trouve = false;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (matriceFactures[i][j].idcl == idClient) {
                Facture& fact = matriceFactures[i][j];
                cout << left << setw(10) << fact.idfact 
                     << setw(15) << fact.montant 
                     << setw(20) << fact.objet 
                     << setw(10) << fact.idcl << endl;
                trouve = true;
            }
        }
    }
    
    if (!trouve) {
        cout << "Aucun paiement trouve.\n";
    }
}

// 10. Afficher par ordre de montant pour un objet donné
void AfficherParOrdreMontantParObjet(const string& objet) {
    cout << "\n=== FACTURES POUR " << objet << " (PAR MONTANT) ===\n";
    
    // Récupérer toutes les factures pour cet objet
    vector<Facture> facturesObjet;
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (matriceFactures[i][j].objet == objet) {
                facturesObjet.push_back(matriceFactures[i][j]);
            }
        }
    }
    
    // Trier par montant (décroissant)
    sort(facturesObjet.begin(), facturesObjet.end(), 
         [](const Facture& a, const Facture& b) {
             return a.montant > b.montant;
         });
    
    // Afficher
    if (facturesObjet.empty()) {
        cout << "Aucune facture trouvee pour cet objet.\n";
        return;
    }
    
    cout << left << setw(10) << "ID Fact" 
         << setw(15) << "Montant" 
         << setw(20) << "Objet" 
         << setw(10) << "ID Client" << endl;
    cout << string(55, '-') << endl;
    
    for (const auto& fact : facturesObjet) {
        cout << left << setw(10) << fact.idfact 
             << setw(15) << fact.montant 
             << setw(20) << fact.objet 
             << setw(10) << fact.idcl << endl;
    }
}

// 11. Objet avec le montant le plus élevé
string MaxMontant() {
    double maxMontant = 0;
    string objetMax = "";
    
    // Calculer le total par objet
    struct TotalObjet {
        string objet;
        double total;
    };
    
    vector<TotalObjet> totaux;
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            string objet = matriceFactures[i][j].objet;
            double montant = matriceFactures[i][j].montant;
            
            // Chercher si l'objet existe déjà
            bool trouve = false;
            for (auto& total : totaux) {
                if (total.objet == objet) {
                    total.total += montant;
                    trouve = true;
                    break;
                }
            }
            
            // Sinon ajouter
            if (!trouve) {
                totaux.push_back({objet, montant});
            }
        }
    }
    
    // Trouver le maximum
    for (const auto& total : totaux) {
        if (total.total > maxMontant) {
            maxMontant = total.total;
            objetMax = total.objet;
        }
    }
    
    return objetMax + " (Total: " + to_string((int)maxMontant) + " FCFA)";
}

// 12. Liste des versements d'un client
void ListeVersementClient(const string& idcl) {
    cout << "\n=== VERSEMENTS DU CLIENT " << idcl << " ===\n";
    
    double total = 0;
    int count = 0;
    
    cout << left << setw(10) << "ID Fact" 
         << setw(15) << "Montant" 
         << setw(20) << "Objet" << endl;
    cout << string(45, '-') << endl;
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (matriceFactures[i][j].idcl == idcl) {
                Facture& fact = matriceFactures[i][j];
                cout << left << setw(10) << fact.idfact 
                     << setw(15) << fact.montant 
                     << setw(20) << fact.objet << endl;
                total += fact.montant;
                count++;
            }
        }
    }
    
    cout << string(45, '-') << endl;
    cout << "Total: " << total << " FCFA (" << count << " versements)\n";
}

// 13. Trier les clients par nom
void TrierClientsParNom() {
    // Copier dans un vecteur pour trier
    vector<Client> clientsTries;
    for (int i = 0; i < nbClients; i++) {
        clientsTries.push_back(tableauClients[i]);
    }
    
    sort(clientsTries.begin(), clientsTries.end(), 
         [](const Client& a, const Client& b) {
             return a.nom < b.nom;
         });
    
    // Recopier dans le tableau original
    for (int i = 0; i < nbClients; i++) {
        tableauClients[i] = clientsTries[i];
    }
    
    cout << "\n=== CLIENTS TRIES PAR NOM ===\n";
    cout << left << setw(10) << "ID" 
         << setw(20) << "Nom" 
         << setw(10) << "Filiere" 
         << setw(10) << "Niveau" << endl;
    cout << string(50, '-') << endl;
    
    for (int i = 0; i < nbClients; i++) {
        cout << left << setw(10) << tableauClients[i].idcl 
             << setw(20) << tableauClients[i].nom 
             << setw(10) << tableauClients[i].filiere 
             << setw(10) << tableauClients[i].niveau << endl;
    }
}

// 14. Trier les factures par montant
void TrierFacturesParMontant() {
    // Copier toutes les factures dans un vecteur
    vector<Facture> toutesFactures;
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (matriceFactures[i][j].idfact != 0) {
                toutesFactures.push_back(matriceFactures[i][j]);
            }
        }
    }
    
    // Trier par montant décroissant
    sort(toutesFactures.begin(), toutesFactures.end(), 
         [](const Facture& a, const Facture& b) {
             return a.montant > b.montant;
         });
    
    cout << "\n=== FACTURES TRIEES PAR MONTANT ===\n";
    cout << left << setw(10) << "ID Fact" 
         << setw(15) << "Montant" 
         << setw(20) << "Objet" 
         << setw(10) << "ID Client" << endl;
    cout << string(55, '-') << endl;
    
    for (const auto& fact : toutesFactures) {
        cout << left << setw(10) << fact.idfact 
             << setw(15) << fact.montant 
             << setw(20) << fact.objet 
             << setw(10) << fact.idcl << endl;
    }
}

// 15. Afficher toutes les données
void AfficherToutesDonnees() {
    cout << "\n=== MATRICE DES FACTURES ===\n";
    cout << left << setw(10) << "ID Fact" 
         << setw(15) << "Montant" 
         << setw(20) << "Objet" 
         << setw(10) << "ID Client" << endl;
    cout << string(55, '-') << endl;
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (matriceFactures[i][j].idfact != 0) {
                Facture& fact = matriceFactures[i][j];
                cout << left << setw(10) << fact.idfact 
                     << setw(15) << fact.montant 
                     << setw(20) << fact.objet 
                     << setw(10) << fact.idcl << endl;
            }
        }
    }
    
    cout << "\n=== TABLEAU DES CLIENTS ===\n";
    cout << left << setw(10) << "ID" 
         << setw(20) << "Nom" 
         << setw(10) << "Filiere" 
         << setw(10) << "Niveau" << endl;
    cout << string(50, '-') << endl;
    
    for (int i = 0; i < nbClients; i++) {
        cout << left << setw(10) << tableauClients[i].idcl 
             << setw(20) << tableauClients[i].nom 
             << setw(10) << tableauClients[i].filiere 
             << setw(10) << tableauClients[i].niveau << endl;
    }
}

// 16. Menu principal
void AfficherMenu() {
    cout << "\n=============================================\n";
    cout << "     SYSTEME DE GESTION DES FACTURES\n";
    cout << "=============================================\n";
    cout << "1.  Initialiser les donnees\n";
    cout << "2.  Afficher toutes les donnees\n";
    cout << "3.  Nombre de clients\n";
    cout << "4.  Total des inscriptions\n";
    cout << "5.  Total inscriptions par filiere\n";
    cout << "6.  Moyenne des mensualites\n";
    cout << "7.  Total paiement par client (ID)\n";
    cout << "8.  Total paiement par niveau\n";
    cout << "9.  Liste paiement par nom etudiant\n";
    cout << "10. Afficher par ordre montant par objet\n";
    cout << "11. Objet avec montant le plus eleve\n";
    cout << "12. Liste versement d'un client (ID)\n";
    cout << "13. Trier clients par nom\n";
    cout << "14. Trier factures par montant\n";
    cout << "15. Quitter\n";
    cout << "=============================================\n";
    cout << "Votre choix (1-15): ";
}

// FONCTION MAIN PRINCIPALE
int main() {
    int choix;
    bool initialise = false;
    
    cout << "BIENVENUE DANS LE SYSTEME DE GESTION DES FACTURES\n";
    
    do {
        AfficherMenu();
        cin >> choix;
        
        switch(choix) {
            case 1:
                RemplirClient();
                RemplirFact();
                initialise = true;
                cout << "\n>>> Donnees initialisees avec succes!\n";
                break;
                
            case 2:
                if (initialise) {
                    AfficherToutesDonnees();
                } else {
                    cout << "\n!!! Veuillez d'abord initialiser les donnees (option 1)\n";
                }
                break;
                
            case 3:
                cout << "\n>>> Nombre de clients: " << NombreClient() << endl;
                break;
                
            case 4:
                cout << "\n>>> Total des inscriptions: " << TotalInscription() << " FCFA\n";
                break;
                
            case 5:
                {
                    string filiere;
                    cout << "\nEntrez la filiere (IR): ";
                    cin >> filiere;
                    cout << ">>> Total inscriptions " << filiere << ": " 
                         << TotalInscriptionParFiliere(filiere) << " FCFA\n";
                }
                break;
                
            case 6:
                cout << "\n>>> Moyenne des mensualites: " << MoyenneMensualite() << " FCFA\n";
                break;
                
            case 7:
                {
                    string idcl;
                    cout << "\nEntrez l'ID du client (ex: Cl001): ";
                    cin >> idcl;
                    cout << ">>> Total paiements client " << idcl << ": " 
                         << TotalPaiementClient(idcl) << " FCFA\n";
                }
                break;
                
            case 8:
                {
                    string niveau;
                    cout << "\nEntrez le niveau (M1 ou M2): ";
                    cin >> niveau;
                    cout << ">>> Total paiements niveau " << niveau << ": " 
                         << TotalPaiementNiveau(niveau) << " FCFA\n";
                }
                break;
                
            case 9:
                {
                    string nom;
                    cout << "\nEntrez le nom complet (ex: Jean diouf): ";
                    cin.ignore();
                    getline(cin, nom);
                    ListePaiementParNom(nom);
                }
                break;
                
            case 10:
                {
                    string objet;
                    cout << "\nEntrez l'objet (inscription/mensualite/Tenue): ";
                    cin >> objet;
                    AfficherParOrdreMontantParObjet(objet);
                }
                break;
                
            case 11:
                cout << "\n>>> " << MaxMontant() << endl;
                break;
                
            case 12:
                {
                    string idcl;
                    cout << "\nEntrez l'ID du client: ";
                    cin >> idcl;
                    ListeVersementClient(idcl);
                }
                break;
                
            case 13:
                TrierClientsParNom();
                break;
                
            case 14:
                TrierFacturesParMontant();
                break;
                
            case 15:
                cout << "\n=============================================\n";
                cout << "     MERCI D'AVOIR UTILISE LE SYSTEME\n";
                cout << "=============================================\n";
                break;
                
            default:
                cout << "\n!!! Choix invalide! Veuillez choisir entre 1 et 15.\n";
        }
        
        if (choix != 15) {
            cout << "\nAppuyez sur Entree pour continuer...";
            cin.ignore();
            cin.get();
            system("cls");  // Pour Windows - utilise "clear" pour Linux/Mac
            // system("clear");  // Décommente cette ligne si tu es sur Linux/Mac
        }
        
    } while (choix != 15);
    
    return 0;
}