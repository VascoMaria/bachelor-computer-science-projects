module Expressoes
( Expr
, constante
, variavel
, (|+|)
, (|*|)
, avalia
)where

data Expr = Constante Int  | Variavel String | Soma Expr Expr | Mult Expr Expr 

constante :: Int -> Expr
constante x = Constante x

variavel :: String -> Expr
variavel = Variavel

(|+|) :: Expr -> Expr -> Expr
(|+|) x y = Soma x y

(|*|) :: Expr -> Expr -> Expr
(|*|) x y = Mult x y


avalia :: [(String, Int)] ->Expr -> Int 
avalia xs (Constante x) = read(show((Constante x)))
avalia xs (Soma a b)  = avalia xs a  + avalia xs b
avalia  xs (Mult a b) = avalia xs a  * avalia xs b
avalia xs (Variavel a) = correExpr xs (Variavel a) 
                      

correExpr :: [(String,Int)] -> Expr -> Int
correExpr [] (Variavel a) = 0
correExpr (x:xs) (Variavel a) | fst x == a = snd x
                              | otherwise = correExpr xs (Variavel a)


instance Eq Expr where 
    (Constante a) == (Constante b) = a==b 
    (Mult a b) == x = (avalia [] (Mult a b) )  == (avalia [] x )
    (Soma a b) == x = (avalia [] (Soma a b) )  == (avalia [] x)
    _ == _ = False


instance Show Expr where
    show (Constante x) = show x
    show (Variavel x) = x
    show (Soma x y) = "("++ show x ++ " + " ++ show y ++ ")"
    show (Mult x y) = "("++ show x ++ " * " ++ show y ++ ")"

