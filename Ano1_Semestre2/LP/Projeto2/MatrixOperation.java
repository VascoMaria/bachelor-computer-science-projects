/**
 * 
 * @author Vasco Maria fc56374
 *
 */
public class MatrixOperation {
	/**
	 * A função isSquare determina se o array bidimensional m é regular (todas as linhas têm o mesmo comprimento) e,
	 *  além disso, se representa uma matriz quadrada.
	 * 
	 * @param m Array bidimensional a ser verificado se é isSquare
	 * @return isSquare = true || isSquare = false   portanto retorna se é isSquare ou não
	 * @requires O numero de linhas e colunas têm que ser um inteiro positivo
	 */
	public static boolean isSquare (int[][] m) {
		boolean isSquare=false;
		int linhaTamanho = m[0].length;
		for(int i = 1;i<m.length;i++) {
			for(int j=0;j<m[i].length;j++) {
				if(linhaTamanho==m[i].length) {
					isSquare=true;
				}else {
					isSquare=false;
				}
			}
		}
		for(int i=0;i<m.length;i++) {
			for(int j=0;j<m[i].length;j++) {
				if(m.length==m[i].length) {
					isSquare=true;					
				}else {
					isSquare=false;
				}									
			}
		}
		return isSquare;		
	}
	
	/**
	 * A função isIdentity verifica se m é a matriz identidade ou seja os valores 
	 * da sua diagonal principal sao iguais a 1 e os restantes são 0
	 * 
	 * @param m Matriz quadrada a ser verificada se é uma matriz identidade
	 * @return isIdentity = true || isIdentity = false  portanto retorna se é uma matriz identidade ou não
	 * @requires A Matriz m tem que ser isSquare
	 * @see isSquare
	 */
	public static boolean isIdentity (int[][] m) {
		boolean isIdentity=true;
		for(int i=0;i<m.length;i++) {
			for(int j=0;j<m[i].length;j++) {
				if((i==j && m[i][j]!=1)||(i!=j && m[i][j]!=0)) {
					isIdentity=false;
				}
			}
		}return isIdentity;
	}
	
	/**
	 * A função diagonal assumindo que m é matriz quadrada, devolve a matriz diagonal de m onde vai retornar uma matriz 
	 * com zeros em todas as posições exceto na diagonal principal, onde os valores são os mesmos da diagonal principal de m
	 * 
	 * @param m Matriz quadrada que vai copiar a diagonal principal para a matriz md
	 * @return md A matriz que vai ser igual na diagonal principal a m e o restante vai ser tudo a 0 
	 * @requires A Matriz m tem que ser isSquare
	 * @see isSquare
	 */
	public static int[][] diagonal (int[][] m){
		int[][] md = new int [m.length][m.length];
		for(int i=0;i<m.length;i++) {
			for(int j=0;j<m[i].length;j++) {
				if(j!=i) {
					md[i][j]=0;
				}
				else if(j==i){
					int temp;
					temp=m[i][j];
					md[i][j]=temp;
				}
				
				
			}
		} return md;
	}
	
	/**
	 * A função devolve a diagonal principal de m sob a forma de um array de inteiros
	 * 
	 * @param m Matriz quadrada que se vai querer a diagonal principal 
	 * @return vd Array que têm a diagonal principal de m em forma de array
	 * @requires A Matriz m têm que ser isSquare
	 * @see isSquare
	 */
	public static int[] diagonalVector (int[][] m) {
		int [] vd = new int [m.length];
		for(int i=0;i<m.length;i++) {
			for(int j=0;j<m[i].length;j++) {
				if(i==j) {
					int temp;
					temp=m[i][j];
					vd[i]= temp;
				}
			}
		} return vd;
	}
		
	/**
	 * A função devolve a matriz transposta de m
	 * 
	 * @param m Matriz que se vai querer obter a transposta 
	 * @return mt Matriz transposta de m 
	 * @requires A Matriz m têm que ser isSquare
	 * @see isSquare
	 */
	public static int[][] transpose (int[][] m){
		int [][] mt =new int [m.length][m.length];
		for(int i =0;i<m.length;i++) {
			for(int j =0;j<m[i].length;j++) {
				if(i!=j) {
					int temp;
					temp = m[i][j];
					mt[j][i]=temp;
				}
				else {
					int temp;
					temp = m[i][j];
					mt[i][j]=temp;
				}
			}
		} return mt;
	}
	
	
	/**
	 * A função devolve o somatório da linha, da coluna, ou da diagonal principal de m,
	 * consoante o valor do parâmetro de entrada type
	 * 
	 * @param m Matriz que vai ser utilizada para somar as suas colunas , ou as suas linhas ou a sua diagonal
	 * @param index identifica a coluna ou a linha a ser feita a soma
	 * @param type desenvolve o somátorio da linha , da coluna ou da diagonal principal consoante o valor do parametro
	 * 			para type = 1 a função devolve a soma da linha index da matriz 
	 * 			para type = 2 a função devolve a soma da coluna index da matriz
	 * 			para type = 3 a função devolve a soma da diagonal da matriz (o valor index é ignorado)
	 * @return retorna o somatório da linha, da coluna, ou da diagonal principal
	 * @requires m == isSquare && 1<=type<=3 && ( 0<= index < m.length || 0<= index < m[i].length ) depende do valor de type
	 * @see isSquare
	 */
	public static int sumCalculation (int[][] m, int index, int type) {
		int soma=0;
		for(int i = 0;i<m.length;i++) {
			for(int j =0;j<m[i].length;j++) {
				if(type == 1) {
					if(i == index) {
						soma+=m[i][j];
					}
				}else if (type == 2) {
					if(j == index) {
						soma+=m[i][j];
					}
				}else if(type == 3){
					if(i==j) {
						soma+=m[i][j];
					}

				}
			}
		} return soma;
	}
	
	
	/**
	 * A função devolve uma matriz em tudo igual a m exceto na linha de índice index, 
	 * esta obtém-se multiplicando os elementos da linha de índice index de m pelo número inteiro scalar
	 * 
	 * @param m Matriz quadrada que é utilizada para irmos obter a multiplicação dos elementos dessa linha por scalar que queremos
	 * @param scalar numero inteiro que vai ser o multiplicador dos elementos da linha index
	 * @param index vai ser o indice da linha
	 * @return multiplicação devolve uma matriz em tudo igual a m exceto na linha index 
	 * 			com a multiplicação dos elementos da linha index por scalar  
	 * @requires m == isSquare && 0<= index < m.length && scalar ser um numero inteiro
	 * @see isSquare
	 */
	public static int[][] multiplyLine (int[][] m, int scalar, int index){
		int [][] multiplicação = new int [m.length][m.length];
		for(int i = 0;i<m.length;i++) {
			for(int j =0;j<m[i].length;j++) {
				if(i == index) {
					int temp;
					temp = m[i][j];
					multiplicação[i][j]=temp*scalar;
				}else {
					multiplicação[i][j] = m[i][j];
				}
				
			}
		} return multiplicação;
	}
	
	
	/**
	 * A função devolve uma matriz em que todas as linhas,exceto a de índice index , se obtêm subtraindo 
	 * das linhas correspondentes de m os valores da linha de índice index da matriz m
	 * 
	 * @param m Matriz quadrada que é utilizada para irmos obter a subtração das linhas dessa matriz
	 * @param index é o indice da linha que vai querer subtrair as outras linhas
	 * @return subtração retorna uma matriz com a linha index igual a m mas as restantes linhas ja com as subtrações
	 * @requires m == isSquare && 0<= index < m.length
	 * @see isSquare
	 */
	public static int[][] subtractLine (int[][] m, int index){
		int [][] subtração = new int [m.length][m.length];
		for(int i = 0;i<m.length;i++) {
			for(int j =0;j<m[i].length;j++) {
				if(i == index) {
				subtração[i][j]=m[i][j];
				}else {
				subtração[i][j]=m[i][j]-m[index][j];
				}
			}
		} return subtração;	 
	}		
}
