/**
 * 
 * @author Vasco Maria fc56374
 *
 */
public class Patient {

	private int identificador;
	private UrgencyStatus tipoUrgencia;
	private int tempoEsperado;
	
	/**
	 *  Patient é um construtor que cria/representa um paciente onde têm varios atributos como um identificador
	 *  um certo tipo de Urgencia e o seu tempo esperado de tratamento
	 * @param identificador numero de ordem de entrada no serviço de urgência
	 * @param tipoUrgencia valor do tipo enumerado UrgencyStatus 
	 * @param tempoEsperado tempo de tratamento esperado
	 */
	public Patient(int identificador, UrgencyStatus tipoUrgencia, int tempoEsperado) {
		this.identificador = identificador;
		this.tipoUrgencia = tipoUrgencia;
		this.tempoEsperado = tempoEsperado;
	}
	
	/**
	 * getIdentificador()
	 * @return devolve o identificador do paciente
	 */
	public int getIdentificador() {
		return identificador;
	}
	
	public void setIdentificador(int identificador) {
		this.identificador=identificador;
	}
	
	/**
	 * getTipoUrgencia()
	 * @return devolve o tipo de urgencia do paciente
	 */
	public UrgencyStatus getTipoUrgencia() {
		return tipoUrgencia;
	}
	
	public void setTipoUrgencia (UrgencyStatus tipoUrgencia) {
		this.tipoUrgencia = tipoUrgencia;
	}
	
	/**
	 * getTempoEsperado()
	 * @return devolve o tempo esperado do paciente
	 */
	public int getTempoEsperado() {
		return tempoEsperado;
	}
	
	public void setTempoEsperado(int tempoEsperado) {
		this.tempoEsperado= tempoEsperado;
	}
	
	/**
	 * toString() devolve uma string com a descrição do paciente 
	 */
	public String toString() {
		return "Patient "+this.identificador+ ": "+this.tipoUrgencia+ " " +this.tempoEsperado + "; ";
	}
}
