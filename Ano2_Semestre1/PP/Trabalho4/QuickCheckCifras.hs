module QuickCheckCifras
( prop_cesarSomaKey
, prop_cesarOrigianl
, prop_vigenereOrigianl
, prop_substituicaoOrigianl
, prop_lenghtEncDecSub
, prop_lenghtEncDecCesar
, prop_chaveVigenere
)where
import Test.QuickCheck
    ( choose, elements, Arbitrary(arbitrary), Gen )
import Control.Monad ( replicateM ) 
import Data.Char ()
import Cifras
    ( cifraCesarDec,
      cifraCesarEnc,
      cifraSubstituicaoEnc,
      cifraSubstituicaoDec,
      cifraVigereDec,
      cifraVigereEnc,
      devolveLetra)

--Teste que usa uma cifra César com chave n, seguida de uma
--cifra César com chave m, que verifica que será o mesmo que usar uma
--cifra César com chave n + m.
prop_cesarSomaKey :: Mensagem->ChaveCesar ->ChaveCesar->Bool
prop_cesarSomaKey xs n m = cifraCesarEnc (cifraCesarEnc msg cN) cM == cifraCesarEnc msg (cN + cM)
        where cN = chaveInt n
              cM = chaveInt m 
              msg = devolveStringMensagem xs

--Teste que cifra uma mensagem e decifra com a mesma chave, 
-- e verifica que reavemos a mensagem original (com o metodo cesar).
prop_cesarOrigianl ::Mensagem -> ChaveCesar -> Bool
prop_cesarOrigianl xs n = cifraCesarDec (cifraCesarEnc msg cN) cN == msg
        where msg = devolveStringMensagem xs
              cN = chaveInt n

--Teste que cifra uma mensagem e decifra com a mesma chave, 
-- e verifica que reavemos a mensagem original (com o metodo vigenere).
prop_vigenereOrigianl ::Mensagem -> ChavePalavra -> Bool
prop_vigenereOrigianl xs s = fst (cifraVigereDec (fst$ cifraVigereEnc msg cS) cS) == msg
       where msg = devolveStringMensagem xs
             cS = map (devolveLetra 0) (chaveString s)

--Teste que cifra uma mensagem e decifra com a mesma chave, 
-- e verifica que reavemos a mensagem original (com o metodo substituicao).
prop_substituicaoOrigianl :: Mensagem -> ChavePalavra -> Bool
prop_substituicaoOrigianl xs s = cifraSubstituicaoDec (cifraSubstituicaoEnc msg cS) cS == msg
        where msg = devolveStringMensagem xs
              cS = chaveString s

--Testa o tamanho de uma mensagem cifrada e verifica queo tamanho 
--da mensagem original é igual a da mensagem cifrada (com o metodo substituição).
prop_lenghtEncDecSub :: Mensagem -> ChavePalavra -> Bool
prop_lenghtEncDecSub xs s = length (cifraSubstituicaoEnc msg cS) == length (cifraSubstituicaoDec msg cS)
        where msg = devolveStringMensagem xs
              cS = chaveString s


--Testa o tamanho de uma mensagem cifrada e verifica queo tamanho 
--da mensagem original é igual a da mensagem cifrada (com o metodo cesar).
prop_lenghtEncDecCesar :: Mensagem -> ChaveCesar -> Bool
prop_lenghtEncDecCesar xs s = length (cifraCesarEnc  msg cS) == length (cifraCesarDec msg cS)
        where msg = devolveStringMensagem xs
              cS = chaveInt s

--Verifica que o metodo vigenere a sua chave na seguinte linha continua a ler do carecter a seguir
--em que terminou a linha anterior e tambem verifica que a chave da proxima mensagem contem os mesmos
--caracteres da chave da linha anterior 
prop_chaveVigenere :: Mensagem -> Mensagem -> ChavePalavra -> Bool
prop_chaveVigenere xs ys s = (all (`elem` keyFuncao1 ) keyFuncao2) && (length keyFuncao1 == length keyFuncao2)
         where msg = devolveStringMensagem xs
               msg2 = devolveStringMensagem ys
               cS = map (devolveLetra 0) (chaveString s)
               keyFuncao1 = snd$ cifraVigereEnc msg cS
               keyFuncao2 = snd$ cifraVigereEnc msg2 keyFuncao1




newtype Mensagem = Mensagem String deriving Show
newtype ChaveCesar = ChaveCesar Int deriving Show
newtype ChavePalavra = ChavePalavra String deriving Show

devolveStringMensagem :: Mensagem -> String
devolveStringMensagem (Mensagem x) = x

chaveInt :: ChaveCesar -> Int
chaveInt (ChaveCesar x) = x

chaveString :: ChavePalavra -> String
chaveString (ChavePalavra x) = x


letrasEpontua :: Gen Char
letrasEpontua = elements (['A'..'Z'] ++ ['a' .. 'z'] ++ " ,.;:!?-()") 

letrasMaiores :: Gen Char
letrasMaiores = elements ['A'..'Z']

letrasMenores :: Gen Char
letrasMenores = elements ['a'..'z']

instance Arbitrary Mensagem where
        arbitrary = do
          l <- choose (1,50) 
          n <- (replicateM l letrasEpontua)
          return $ Mensagem n

instance Arbitrary ChaveCesar where 
    arbitrary = do
          l <- choose (1,10)
          return $ ChaveCesar l

instance Arbitrary ChavePalavra where
        arbitrary = do 
          h <- choose (1, 2) :: Gen Int
          case h of
           1 -> do l <- choose (1,50) 
                   n <- (replicateM l letrasMaiores)
                   return $ ChavePalavra n
           2 -> do l <- choose (1,50) 
                   n <- (replicateM l letrasMenores)
                   return $ ChavePalavra n   


