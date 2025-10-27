% Facts
parent(rahul, anita).
parent(rahul, rohan).
parent(kavita, anita).
parent(kavita, rohan).

% Rule
mother(X, Y) :- parent(X, Y), female(X).
father(X, Y) :- parent(X, Y), male(X).

% More facts
male(rahul).
female(kavita).
female(anita).
male(rohan).




/** examples

?- parent(rahul, anita).
true.

?- mother(kavita, rohan).
true.

?- father(rahul, X).
X = anita ;
X = rohan.

?- mother(X, anita).
X = kavita.

**/