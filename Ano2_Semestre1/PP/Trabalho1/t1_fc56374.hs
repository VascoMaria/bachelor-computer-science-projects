checksum :: [Int]->[Int]
checksum xs = elemento (mult xs) ++ xs

mult :: [Int]->[Int]
mult xs = [(xs!!i)*(i+1)|i<-[0..length xs -1]]

elemento :: [Int] -> [Int]
elemento m = [x| x <-[0..9], (x + sum m) `mod` 10 == 0 ]

palavras :: [String]
palavras = [a:b:c:d:[e] |a<-vogais,b<-consoantes,c<-vogais,d<-vogais,e<-consoantes,c/=d]

vogais :: [Char]
vogais = ['a','e','i','o','u']

consoantes :: [Char]
consoantes = ['b','c','d','f','g','h','j','k','l','m','n','p','q','r','s','t','v','y','w','x','z']
