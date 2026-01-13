votosCandidato :: [(String,(String,String,String))] -> String -> Int
votosCandidato xs nome = foldl(\acc x -> acc+ fst(pontoVotoDeUmPais nome (snd x))) 0 xs

votosErank :: String ->  [(String,(String,String,String))] -> (Int,Int)
votosErank nome  xs = (votosCandidato xs nome , maximum (posicoesVoto (map snd xs) nome))

posicoesVoto ::[(String,String,String)] -> String -> [Int]
posicoesVoto [] _  = []
posicoesVoto (x:xs) nome = snd(pontoVotoDeUmPais nome x) : posicoesVoto xs nome
                        
pontoVotoDeUmPais :: String -> (String,String,String) ->(Int, Int)
pontoVotoDeUmPais  d (a,b,c) | d == a = (3,3)
                | d == b = (2,2)
                | d == c = (1,1)
                |otherwise = (0,0)

vencedorEleicao :: [(String,(String,String,String))] -> String
vencedorEleicao xs = snd (maximum (ordenaPais xs xs))

ordenaPais:: [(String,(String,String,String))] -> [(String,(String,String,String))] -> [((Int ,Int),String)]
ordenaPais [] _ = []
ordenaPais _ [] = []
ordenaPais xs (y:ys) = (votosErank (fst y) xs ,fst y) : ordenaPais xs ys