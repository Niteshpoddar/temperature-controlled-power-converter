# GitHub Upload Steps

## Option A — Upload through the GitHub website

1. Sign in to GitHub.
2. Click **New repository**.
3. Repository name: `temperature-controlled-power-converter`.
4. Choose **Public** if you want recruiters to view it.
5. Do not add a separate README when creating the repository because this package already contains one.
6. Create the repository.
7. Open the repository and choose **Add file -> Upload files**.
8. Extract this ZIP on your computer.
9. Upload the contents of the `temperature-controlled-power-converter` folder.
10. Commit with a message such as `Initial project upload`.

## Option B — Git commands on Windows

Open Command Prompt or PowerShell inside the extracted project folder:

```bash
git init
git add .
git commit -m "Initial project upload"
git branch -M main
git remote add origin https://github.com/YOUR_USERNAME/temperature-controlled-power-converter.git
git push -u origin main
```

If Git asks for your identity first:

```bash
git config --global user.name "Your Name"
git config --global user.email "your-email@example.com"
```

Replace `YOUR_USERNAME` with your actual GitHub username.

## Recommended repository description

`Arduino-based temperature and closed-loop power-control system using LM35 sensing, high-frequency PWM, MOSFET-driver control, ADC voltage feedback, relay actuation and I2C LCD monitoring.`

## Recommended topics

`arduino`, `embedded-systems`, `power-electronics`, `pwm`, `adc`, `lm35`, `closed-loop-control`, `buck-boost`, `mosfet`, `i2c`, `temperature-control`
