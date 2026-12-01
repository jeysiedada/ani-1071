Le compilateur transforme le code source en instructions machine et produit un fichier exécutable distinct.
L’exécutable contient le code nécessaire au lancement et n’a pas besoin de relire le fichier `.cpp`.
Supprimer le fichier source après compilation ne modifie pas l’exécutable déjà créé ; il peut donc encore fonctionner.
Un programme peut être distribué sous forme d’exécutable sans inclure son code source.
Le code source reste utile pour corriger, adapter, auditer ou recompiler le programme.