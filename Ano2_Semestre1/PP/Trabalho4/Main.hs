import System.Environment ( getArgs )
import System.IO ()
import Cifras (devolveLetra,cifraCesarEnc, cifraCesarDec, cifraVigereEnc, cifraVigereDec, cifraSubstituicaoEnc, cifraSubstituicaoDec)
import Data.List ()
import Data.Char (isLetter, isDigit)
import GHC.Cmm (CmmNode(args))
import Auxiliar (verificaArgs, verifyVigenere, vigeEncDec)
import Test.QuickCheck ( quickCheck )
import Control.Monad ( forever )
import QuickCheckCifras
    ( prop_cesarSomaKey,
      prop_cesarOrigianl,
      prop_vigenereOrigianl,
      prop_substituicaoOrigianl,
      prop_lenghtEncDecSub,
      prop_lenghtEncDecCesar,
      prop_chaveVigenere )


dispatch :: [String]->[Char] ->IO ()
dispatch args txt
  |args !!0 == "cesar" && args !!1 =="enc" && all isDigit (args!!2) = putStrLn$ cifraCesarEnc txt (read (args!!2))
  |args !!0 == "cesar" && args !!1 =="dec" && all isDigit (args!!2) = putStrLn$ cifraCesarDec txt (read (args!!2))
  |args !!0 == "substitui" && args !!1 =="enc" && all isLetter (args!!2)= putStrLn$ cifraSubstituicaoEnc txt (args!!2)
  |args !!0 == "substitui" && args !!1 =="dec" && all isLetter (args!!2)= putStrLn$ cifraSubstituicaoDec txt (args!!2)



quickExpli :: [String] ->IO ()
quickExpli args     |args !! 0 == "-t" = do quickCheck prop_cesarSomaKey
                                            quickCheck prop_cesarOrigianl
                                            quickCheck prop_vigenereOrigianl
                                            quickCheck prop_substituicaoOrigianl
                                            quickCheck prop_lenghtEncDecSub
                                            quickCheck prop_lenghtEncDecCesar
                                            quickCheck prop_chaveVigenere
                    |otherwise = putStrLn $ "Utilização:\n"++
                                            "Main -t -- Corre os testes \nMain método direçao chave" ++
                                            "\nSe usar o método : \n -cesar -> direção pode ser enc ou dec," ++
                                            " e a chave tem de ser um inteiro >= 0; \n -vigenere -> direção pode ser enc ou dec,"++
                                            " e a chave tem de ser uma palavra; \n -substitui -> direção pode ser enc ou dec,"++
                                            " e a chave tem de ser uma palavra."

mainrecursion ::[Int] -> String-> IO ()
mainrecursion ns d = do
                      txt <-getLine
                      let vigenere =  vigeEncDec d txt ns
                      putStrLn $ fst vigenere
                      mainrecursion (snd vigenere) d


main = do
    args <-getArgs
    if verificaArgs args then
                          if verifyVigenere args then do
                            let positionKey = map (devolveLetra 0) (args !! 2)
                            txt <-getLine 
                            let vigenere = vigeEncDec (args !! 1) txt positionKey 
                            putStrLn $ fst vigenere
                            mainrecursion  (snd vigenere) (args !! 1)
     
                          else do  
                          forever $ do
                            txt <- getLine
                            dispatch args txt
    else  quickExpli args
-- amar pelos dois : Resposta do Bonus