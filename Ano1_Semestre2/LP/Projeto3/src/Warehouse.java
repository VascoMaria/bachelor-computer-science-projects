/**
 * 
 * @author Vasco Maria fc56374
 *
 */
public class Warehouse {
	public static final String EOL = System.getProperty("line.separator");
	
	private int howMany=0;	
	private Article[] articles;
	private String prefixo;
	private int maxArtigos;
	
/**
 * É um construtor que receba como parâmetros o número máximo de artigos 
 * diferentes que o armazém poderá ter e o prefixo comum a todas as caixas
 * @param maxDiferentes numero maximo de artigos diferentes que o Warehouse pode ter
 * @param bx prefixo que vai ser comum a todas as caixas
 * @requires bx != null && maxDiferentes>0
 */
	public Warehouse(int maxDiferentes, String bx ) {
		this.prefixo = bx;
		this.maxArtigos = maxDiferentes;
		this.articles = new Article [maxDiferentes];
	}
	
	/**
	 *  inCatalong verifica se um artigo com código code está já definido no armazém, mesmo que tenha stock zero
	 * @param code codigo que se vai verificar
	 * @return true || false  depende se o artigo ja esta definido no Warehouse devolve true se nao tiver devolve falso
	 */
	boolean inCatalog(String code) {
		 for(int i =0;i<this.howMany;i++) {
			 if(this.articles[i].codigo().equals(code))
				 return true;
		 }
		 return false;
	}
	
	/**
	 * addArticle adiciona um novo artigo com as características dadas assumindo que um artigo com o 
	 * codigo code nao existe definido no Warehouse
	 * @param code codigo a ser que vai ser do artigo adicionado
	 * @param description descrição do artigo a ser adicionado
	 * @param volume volume do artigo a ser adicionado 
	 * @param weight peso do artigo a ser adicionado
	 * @param quantityInStock o numero que vai existir em stock do artigo no warehouse
	 * @requires quantityInStock>0 && volume>0  && weight>0
	 */
	void addArticle(String code, String description, double volume, double weight, int quantityInStock) {
		Article ar = new Article (code,description,volume,weight,quantityInStock);
		this.articles[howMany]=	ar;
		this.howMany ++;
	}
	
	
	/**
	 * articleVolumeWeight devolve o  volume e peso do artigo com codigo code
	 * @param code codigo do artigo que se vai querer o volume e o peso 
	 * @return volueWeight um array com dois elementos double que na posição [0] devolve o volume e na [1] devolve o peso
	 * @requires code tem que existir no Warehouse
	 */
	double[] articleVolumeWeight(String code) {
		double[] voluWeight = new double  [2];
		double volume, peso ;
		for(int i = 0 ; i<this.articles.length;i++) {
			if(this.articles[i].codigo().equals(code)) {
				volume = this.articles[i].volume();
				peso = this.articles[i].peso();
				voluWeight[0] = volume;
				voluWeight[1] = peso;
			}
		} return voluWeight;
	}

/**
* validOrder verifica se existe algum erro na description e com isto passa por muitos testes caso
* tenho algum erro na description a função devolve o erro caso esteja tudo bem na description devolve uma descrição valida ,
* verifica o caso que nao começa com uma caixa , o caso que uma caixa nao fique fechada , o caso que o volume dos artigos excede 
* o volume da encomenda , verifica o caso se fechar uma caixa errada , verifica se existe stock para todos os artigos que estao na description
* @param description descrição que contém os artigos e tampas 
* @return VALID_ORDER se description for valida || NO_BOX_START ||UNCLOSED_BOX || ORDER_VOLUME_EXCEEDS_BOX || MISMATCHED_BOX_COVER || NO_AVAILABLE_STOCK
* caso se ja invalida a description
*/
	OrderStatus validOrder(String description) {
			String [] descrição = description.split(" ");
				
			//NO_BOX_START
		{	char[] letras=descrição[0].toCharArray();
			char[] prefixo =this.prefixo.toCharArray();
			if(letras[0]!=prefixo[0] && letras[1]!=prefixo[1]) {
				return OrderStatus.NO_BOX_START;
			}
		}	
			
			//UNCLOSED_BOX
		{	ArrayStack<String> stack = new ArrayStack<String>();
			for(int i =0;i<descrição.length;i++) {	    
				char c = descrição[i].charAt(0);
				char v = descrição[i].charAt(1);
				char c2 = descrição[i].charAt(descrição[i].length()-1);
				char v2 = descrição[i].charAt(descrição[i].length()-2);
				char[] p = this.prefixo.toCharArray();
					if(c == p[0] && v == p[1])
			            stack.push(descrição[i]);
			        else if(p[0] ==c2 && p[1] == v2 ) {
			            if(stack.isEmpty())
			               return OrderStatus.UNCLOSED_BOX;
			            else if(inverso(stack.peek()) == descrição[i])
			                stack.pop();
			            }
			           else if(i==descrição.length-1 && !stack.isEmpty()) {
			                return OrderStatus.UNCLOSED_BOX;	
			                }	            		    
				}
			
			}
		
			//VolumeExceeds
		
//		{	ArrayStack<Article> stack = new ArrayStack<Article>();
//			double somaArt=0;
//			double box=0;
//			for(int i=0;i<descrição.length;i++) {
//				char c = descrição[i].charAt(0);
//				char v = descrição[i].charAt(1);
//				char[] p = this.prefixo.toCharArray();
//				if(inCatalog(descrição[i])) {
//						stack.push(fetchArticle(descrição[i]));
//					
//				}
//				else if (!inCatalog(descrição[i])) {
//					if(stack.peek().codigo()!=inverso(descrição[i])) {
//					do {
//						somaArt=somaArt+stack.peek().volume();
//						stack.pop();
//					}while(stack.peek().codigo()!=inverso(descrição[i]));
//					
//					box=stack.peek().volume();
//					if(box<somaArt) {
//						return OrderStatus.ORDER_VOLUME_EXCEEDS_BOX;
//					}else {
//						somaArt=0;
//						box=0;
//					}
//				}}
//			
//					
//			}
//		}
		
		
		//NoAvailableStock
		{	ArrayStack<String> stack = new ArrayStack<String>();
			for(int i=0;i<descrição.length;i++) {
				char[] p = this.prefixo.toCharArray();	
				if(inCatalog(descrição[i])) {
						if(fetchArticle(descrição[i]).stock()>=1) {
							fetchArticle(descrição[i]).removeStock(1);
						} else if(fetchArticle(descrição[i]).stock()<=0) {
							return OrderStatus.NO_AVAILABLE_STOCK;
						}
							
					}
				}

				
			
			}	
			
			//MismatchCover
		{ 	ArrayStack<String> stack = new ArrayStack<String>();
			for(int i=0;i<descrição.length;i++) {
				char c = descrição[i].charAt(0);
  				char v = descrição[i].charAt(1);
				char c2 = descrição[i].charAt(descrição[i].length()-1);
				char v2 = descrição[i].charAt(descrição[i].length()-2);
  				char[] p = this.prefixo.toCharArray();
  				if(inCatalog(descrição[i])) {
  					if(c==p[0] && v==p[1]) {
  						stack.push(descrição[i]);
  					}			
  				}	
  				else if (p[0] ==c2 && p[1] == v2) {
  					if(inverso(descrição[i]).equals(stack.peek())) {
  						stack.pop();
  					}
  					else if(inverso(descrição[i])!=stack.peek()) {
  						return OrderStatus.MISMATCHED_BOX_COVER;
  					}
  				}
			}
		
		}		
		
			return OrderStatus.VALID_ORDER; 
			 
			

		
						
	}		
	
	/**
	 * inverso é um metodo que retorna o inverso da string caixa
	 * @param caixa é a string dada que se quer obter o inverso
	 * @return inverso da string dada
	 */
	private static String inverso (String caixa) {
        if (caixa.length()== 1) {
            return caixa;
        } else {
            return inverso (caixa.substring (1)) + caixa.charAt (0);
        }
    }
	/**
	 * putOrder remove uma unidade de stock dos artigos que estão contidos na description e cria e devolve uma string
	 * contendo a sucessão de instruções correspondentes
	 * @param descrição que contém os artigos e tampas 
	 * @return uma string contendo a sucessão de instruções correspondentes
	 * @requires isValid(description)
	 */
	String putOrder(String description) {
		String [] descrição = description.split(" ");
		StringBuilder sb = new StringBuilder();
		String texto;
		String textoSaida = null;
		ArrayStack<String> stack = new ArrayStack<String>();

		stack.push(descrição[0]);
		
			for(int j =0;j<descrição.length;j++) {
				char c1 = descrição[j].charAt(0);
				char v1 = descrição[j].charAt(1);
				char[] p = this.prefixo.toCharArray();
				Article last1 =fetchArticle(stack.peek());
				if(c1 == p[0] && v1 == p[1] && j!=0) {
		            stack.push(descrição[j]);
		            }
				Article last =fetchArticle(stack.peek());
											
					if(inCatalog(descrição[j])){
						Article current =fetchArticle(descrição[j]);
						current.removeStock(1);
						 
						 char[] c = current.codigo().toCharArray();
						 char[] v = this.prefixo.toCharArray();
						if(j==0 ) {
							sb.append("Go fetch "+current.descrição()+" and put it on the table"+EOL); 							
						}  else if(c1==p[0]&&v1==p[1]&&j!=0){
							sb.append("Go fetch "+current.descrição()+" and put it in "+last1.descrição()+EOL);
						}else if(descrição[j]!=stack.peek()) {
							sb.append("Go fetch "+current.descrição()+" and put it in "+last.descrição()+EOL);
						}
						else {
							sb.append("Go fetch "+current.descrição()+" and put it in "+last.descrição()+EOL);
						}
					}
					else if(inverso(stack.peek()).equals(descrição[j])) {
						sb.append("Go fetch the cover of "+last.descrição()+" and close it"+EOL);
						stack.pop();
					
					}		 
		}
		textoSaida=sb.toString();
		return textoSaida;
	}
		
	/**
	 * fetchArticle é o metodo que devolve o artigo que existe em warehouse atraves do codigo dado na string 
	 * @param code string vai ser o codigo a ser verificado se existe um artigo com esse codigo
	 * @return null || this.articles se o artigo existir com o codigo dado na string
	 */
		private Article fetchArticle(String code) {
			for(int i =0;i<this.articles.length;i++) {
				if(this.articles[i].codigo().equals(code))
					return this.articles[i];
			}
			return null;
		}	
	




	/**
	 * orderVolumeWeight devolve o volume e o peso da encomenda num array  onde o volume é a caixa que contém a encomenda e o 
	 * peso é a soma de todos os artigos que compõem a encomenda 
	 * @param description descrição que contém os artigos e tampas 
	 * @return resultado que é um array com dois elementos na posição [0] devolve o volume da encomenda e na [1] devolve o peso da encomenda
	 * @requires isValid(description)
	 */
	double[] orderVolumeWeight(String description) {
		String [] descrição = description.split(" ");
		double[] resultadoSoloV;
		double[] resultadoSoloP;
		double[] resultado= {0,0};
		resultadoSoloV=articleVolumeWeight(descrição[0]);
		resultado[0]=resultadoSoloV[0];
		for(int j =0;j<descrição.length;j++) {
			if(inCatalog(descrição[j])) {
				resultadoSoloP=articleVolumeWeight(descrição[j]);
				resultado[1]=resultado[1]+resultadoSoloP[1];
			}
		}
		return resultado;
		
	}

}
