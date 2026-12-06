# Le marchand ambulant

## Le but
Le joueur achète et revend des denrées entre trois marchés pendant trente jours de jeu qui durent cinq minutes afin d'atteindre un capital cible, tout en gérant un chargement limité, les délais de trajet et l'évolution des prix.

## Les règles
- Le joueur se déplace et agit entre trois marchés avec un chargement limité ; les trajets entre marchés prennent des jours.
- Il existe trois sortes de denrées : périssable (qui se perd en route), lourde (qui coûte au transport) et rare (au prix instable).
- Les prix montent quand on achète, baissent quand on vend, et sont bousculés par des événements comme la pluie ou la fête.
- La courbe des prix de chaque denrée est tracée par `NKGui`.
- La logique dans `regles/` ne dépend pas de `NKWindow`, `NKCanvas` ni `NKGui`, et le test console dans `tests/` vérifie la logique sans fenêtre ni clavier.

## La victoire
Le joueur gagne s'il atteint le capital cible avant la fin de la partie.

## La défaite
Le joueur perd s'il n'a plus de quoi acheter ou s'il n'atteint pas le capital cible à la fin des conditions prévues.

## La contrainte : « souris seule, sans clic »
Comment mon jeu la respecte : toutes les actions du joueur (choisir une denrée, acheter, vendre, choisir un marché pour voyager et naviguer sur l'écran) s'effectuent uniquement avec le mouvement et le positionnement de la souris (par exemple en maintenant le curseur sur une zone ou un bouton pendant un court temps d'activation), sans utiliser le clavier ni cliquer avec la souris.




 
