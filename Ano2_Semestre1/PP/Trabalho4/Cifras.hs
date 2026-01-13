module Cifras
( cifraCesarEnc
, cifraCesarDec
, cifraVigereEnc
, cifraVigereDec
, cifraSubstituicaoEnc
, cifraSubstituicaoDec
, devolveLetra 
)where

import Data.Char ( isLetter, isUpper, toLower, toUpper )
import Data.List ( elemIndex, nub )
import Data.Maybe ( fromJust )
cifraCesarEnc :: [Char] -> Int -> [Char]
cifraCesarEnc [] _ = []
cifraCesarEnc (t:txt) key                 
            |isLetter t &&  isUpper t = (['A'..'Z'] !! recuaAvanca (devolveLetra 0 t + key) "enc" ): cifraCesarEnc txt key
            |isLetter t  = (['a'..'z'] !! recuaAvanca (devolveLetra 0 t + key) "enc"  ): cifraCesarEnc txt key
            |otherwise = t: cifraCesarEnc txt key

devolveLetra :: Int -> Char -> Int
devolveLetra n c   
                  | isUpper c && c == (['A'..'Z']!! n) =n
                  | c == (['a'..'z']!! n) =n
                  |otherwise = devolveLetra (n+1) c

recuaAvanca :: Int -> String -> Int
recuaAvanca x c 
      |c == "dec" && x <0 = 26+x
      |c == "enc" && x >25 = x-26
      |otherwise = x

cifraCesarDec :: [Char] -> Int -> [Char]
cifraCesarDec [] _ = []
cifraCesarDec (t:txt) key 
            |isLetter t &&  isUpper t = (['A'..'Z'] !! recuaAvanca (devolveLetra 0 t - key) "dec" ): cifraCesarDec txt key
            |isLetter t  = (['a'..'z'] !! recuaAvanca (devolveLetra 0 t - key) "dec" ): cifraCesarDec txt key
            |otherwise = t: cifraCesarDec txt key

cifraVigereEnc :: [Char] -> [Int] -> ([Char],[Int])
cifraVigereEnc ls key  = (vigereTxt (ls) tC , vigenereKey ls key)
            where tC = tamanhoEmChave (length ls) key

tamanhoEmChave :: Int ->[Int] ->[Int]
tamanhoEmChave x  key  
             | x > length key = tamanhoEmChave x (key++key)
             |otherwise = key

vigenereKey :: [Char] -> [Int] -> [Int]
vigenereKey [] key = key
vigenereKey _ [] = []
vigenereKey (t:txt) (k:keyt)
             |isLetter t = vigenereKey txt (keyt ++ [k])
             |otherwise =vigenereKey txt (k:keyt)


vigereTxt :: [Char] -> [Int] -> [Char]
vigereTxt [] _  = []
vigereTxt (t:txt) keyt  
            |isLetter t &&  isUpper t = (['A'..'Z'] !! recuaAvanca (devolveLetra 0 t + (keyt !! 0)) "enc")
                                                                                    :vigereTxt txt (tail keyt) 
            |isLetter t  = (['a'..'z'] !! recuaAvanca (devolveLetra 0 t + (keyt !! 0)) "enc")
                                                                                    :vigereTxt txt (tail keyt) 
            |otherwise = t:vigereTxt txt (keyt) 

cifraVigereDec :: [Char] -> [Int] -> ([Char],[Int])
cifraVigereDec ls key  = (vigereTxtDec (ls) tC , vigenereKey ls key)
      where tC = tamanhoEmChave (length ls) key

vigereTxtDec :: [Char] -> [Int]  -> [Char]
vigereTxtDec [] _  = []
vigereTxtDec(t:txt) keyt 
            |isLetter t &&  isUpper t = (['A'..'Z'] !! recuaAvanca (devolveLetra 0 t - (keyt !! 0)) "dec")
                                                                                    :vigereTxtDec txt (tail keyt)
            |isLetter t  = (['a'..'z'] !! recuaAvanca (devolveLetra 0 t - (keyt !! 0)) "dec")
                                                                                    :vigereTxtDec txt (tail keyt) 
            |otherwise = t:vigereTxtDec txt keyt 


cifraSubstituicaoEnc ::[Char] -> [Char] -> [Char]
cifraSubstituicaoEnc txt key= substEncDec txt (nub (map toUpper key ++ ['A'..'Z'])) "enc"

cifraSubstituicaoDec ::[Char] -> [Char] -> [Char]
cifraSubstituicaoDec txt key= substEncDec txt (nub (map toUpper key ++ ['A'..'Z'])) "dec"

substEncDec :: [Char] -> [Char] -> String -> [Char]
substEncDec [] _ _  = []
substEncDec (t:txt) key mode 
            |isLetter t && isUpper t && mode == "enc" = toUpper (key!! (devolveLetra 0 t) ):substEncDec txt key mode 
            |isLetter t && mode == "enc" = toLower  (key!! (devolveLetra 0 t) ):substEncDec txt key mode
            |isLetter t && isUpper t && mode == "dec" = toUpper (['A'..'Z']!!fromJust (elemIndex (toUpper t)key)  )
                                                                                        :substEncDec txt key mode
            |isLetter t  && mode == "dec" = toLower (['a'..'z']!!fromJust (elemIndex (toUpper t) key)  )
                                                                                        :substEncDec txt key mode 
            |otherwise= t: substEncDec txt key mode                                                             

