using UnityEngine;

public class StartScreenManager : MonoBehaviour
{
    [Header("UI Groups")]
    public GameObject StartScreenGroup; // Assign the folder with Title/Subtext
    public GameObject GameplayHUD;       // Assign the folder with Score/Timer/Map
    public GameObject ArrowIndicator;     // Assign the arrow indicator GameObject
    public GameObject EngineSound;       // Assign the engine sound GameObject

    [Header("Camera Setup")]
    public GameObject cameraPivot;
    public MonoBehaviour CameraFollow;

    private bool gameStarted = false;

    void Start()
    {
        // Initial State
        StartScreenGroup.SetActive(true);
        GameplayHUD.SetActive(false); // Hide the HUD initially
        ArrowIndicator.SetActive(false); 
        EngineSound.SetActive(false); // Ensure engine sound is off at start
        
        if (CameraFollow != null) 
            CameraFollow.enabled = false;
    }

    void Update()
    {
        if (!gameStarted)
        {
            cameraPivot.transform.Rotate(Vector3.up, 10f * Time.deltaTime);

            if (Input.anyKeyDown)
            {
                StartGameplay();
            }
        }
    }

    void StartGameplay()
    {
        gameStarted = true;

        // Swap UI
        StartScreenGroup.SetActive(false);
        GameplayHUD.SetActive(true);
        ArrowIndicator.SetActive(true);
        EngineSound.SetActive(true);

        // Reset Camera
        Camera.main.transform.SetParent(null);
        if (CameraFollow != null) 
            CameraFollow.enabled = true;

        this.enabled = false; 
    }
}