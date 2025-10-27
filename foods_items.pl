/* facts*/
food(apples).
food(chicken).
food(peanuts).

/* rules */
likes(john, X) :-
  food(X).
eats(bill, X) :-
 food(X).
eats(sue, X) :-
  eats(bill, X).

/** <examples>
?- likes(john,orange).
?- likes(sue, peanuts).
?-eats(bill,chicken).
?- eats(john,apples).
*/
