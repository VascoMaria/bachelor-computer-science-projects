module Auxiliar
( verificaArgs
, verifyVigenere 
, vigeEncDec
)where

import Cifras (cifraVigereEnc, cifraVigereDec)
import Data.List ()
import Data.Char (isLetter, isDigit)
verificaArgs :: [String] ->Bool
verificaArgs args = (length args == 3 && verifyCesar args) || 
                    (length args == 3 && verifyVigenere args) ||   
                    (length args == 3 && verifySubstitui args) 

verifyCesar :: [String] -> Bool
verifyCesar args = args !! 0 == "cesar" && cifraDirecao (args!!1) && all isDigit (args!!2)

verifyVigenere :: [String] -> Bool
verifyVigenere args = args !! 0 == "vigenere" && cifraDirecao (args!!1) && all isLetter (args!!2)

verifySubstitui :: [String] -> Bool
verifySubstitui args = args !! 0 == "substitui" && cifraDirecao (args!!1) && all isLetter (args!!2)

cifraDirecao :: String -> Bool
cifraDirecao cD  = cD == "enc" || cD == "dec"

vigeEncDec :: String -> String-> [Int]-> ([Char],[Int])
vigeEncDec s txt ps
             | s =="enc" = cifraVigereEnc txt ps
             | otherwise = cifraVigereDec txt ps 