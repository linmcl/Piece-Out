# projet_LOA_2024

## Description du projet

Ce projet est le projet final du cours de Langages à Objet Avancés, basé sur le jeu Piece Out. Il inclut toutes les spécifications demandées dans le sujet. Le projet comprend un menu textuel dans le terminal, ainsi que des niveaux jouables dans une fenêtre SFML. Pour modéliser ce projet, nous avons utilisé une variété de patrons de conception tels que MVC (Modèle-Vue-Contrôleur), Flyweight, Static Factory ou Builders.

De plus pour une majoriter du code du modele nous avons implémenté des tests unitaires pour éviter un maximum regression des fonctionnalité.  


## Executer le projet

```bash
make
```

Une fois le projet lancé et sur le menu textuel terminal, pour lancer une partie il suffit d'indiquer dans le terminal le numero du niveau. 

Cela ouvrira une fenêtre avec le niveau sélectionné.

Il suffit de fermer la fenêtre pour revenir au menu principal et changer de niveau.

Utiliser les commandes e, q, exit, quit pour quitter le jeu.

## Développeurs

Michel LIN, Mattyas MARQUES MARTINS

## Execution des tests

```bash
make tests
```

Pour chaque fichier de test, il y a sommaire et a la toute fin il y a un sommaire des réussite de tout les tests effectué.

Il y a un total de 35 tests