using UnityEngine;
using TMPro; // Required for TextMeshPro UI

public class GameManager : MonoBehaviour
{
    [Header("UI Elements")]
    public TMP_Text scoreText;
    public TMP_Text timerText;
    public TMP_Text centerMessageText;

    [Header("Game Settings")]
    public float timeLimit = 60f; 

    private int coinsCollected = 0;
    private int totalCoins;
    private float currentTime;
    private bool isGameOver = false;

    void Start()
    {
        //automatically find how many coins are in the map
        totalCoins = GameObject.FindGameObjectsWithTag("Coin").Length;

        currentTime = timeLimit;
        centerMessageText.text = ""; // hide center message
        UpdateUI();
    }

    void Update()
    {
        if (isGameOver) return; // stop running if game is over

        //timer
        currentTime -= Time.deltaTime; // deltatime=time passed since last frame

        if (currentTime <= 0)
        {
            currentTime = 0;
            GameOver(false); // time ran out, player loses
        }

        UpdateUI();
    }

    // coin script will call this 
    public void CollectCoin()
    {
        if (isGameOver) return;

        coinsCollected++;
        UpdateUI();

        if (coinsCollected >= totalCoins)
        {
            GameOver(true); // collected everything, player wins 
        }
    }

    void UpdateUI()
    {
        scoreText.text = "OBJECTIVE: \nCOLLECT ALL THE COINS! \n\nCoins: " + coinsCollected + " / " + totalCoins;

        // matf.ceil rounds time up to show whole seconds instead of decimals 
        timerText.text = "Time: " + Mathf.Ceil(currentTime).ToString() + "s";
    }

    void GameOver(bool didWin)
    {
        isGameOver = true;
        if (didWin)
        {
            centerMessageText.text = "YOU WIN!\nAll coins collected!";
            centerMessageText.color = Color.green;
        }
        else
        {
            centerMessageText.text = "GAME OVER!\nTime ran out.";
            centerMessageText.color = Color.red;

        }
    }
}